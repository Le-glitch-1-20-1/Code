#!/usr/bin/env python3

from concurrent.futures		import ThreadPoolExecutor, as_completed
from datetime				import datetime
from pathlib				import Path
import gzip
import psutil
import io
import json
import os
import re
import shutil
import sys
import tempfile
import threading

if sys.stdout.encoding and sys.stdout.encoding.lower() != "utf-8":
	sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf-8")

BASE_DIR = Path(__file__).resolve().parent
TEMPLATE_DIR = BASE_DIR / "Template"
TEMPLATE_HTML_PATH = TEMPLATE_DIR / "file-report.html"
TEMPLATE_CSS_PATH = TEMPLATE_DIR / "file-report.css"
TEMPLATE_JS_PATH = TEMPLATE_DIR / "file-report.js"

TEXTS = {
	"scanning": "Scanning",
	"folders": "folders",
	"report_generated": "Report generated",
	"compressed": "Compressed version",
	"errors_encountered": "Errors encountered",
	"errors_suffix": "errors",
	"errors_file": "errors-report.txt",
	"errors_header": "=== Error Report ===",
	"generated_on": "Generated on",
	"total_errors": "Total number of errors",
	"access_denied_folder": "Access denied to a folder in",
	"path_not_found": "Path not found",
	"error_folder": "Error while processing folder",
	"access_denied_partition": "Access denied to partition",
	"error_partition": "Error while processing partition",
	"template_missing": "Error: template file missing",
	"default_output": "Output/result.html",
}

class DualProgressBar:
	def __init__(self, total_parts, width=28):
		self.total_parts = max(total_parts, 1)
		self.done_parts = 0
		self.current_label = "Initialisation..."
		self.current_files = 0
		self.width = width
		self.start = datetime.now()
		self.lock = threading.Lock()
		self._printed = False

	def _format_elapsed(self):
		sec = int((datetime.now() - self.start).total_seconds())
		mins, secs = divmod(sec, 60)
		return f"{mins:02d}:{secs:02d}"

	def _truncate(self, text, max_len=42):
		if len(text) <= max_len:
			return f"{text:<{max_len}}"
		return "…" + text[-(max_len - 1):]

	def set_current(self, label, files_count=None):
		with self.lock:
			self.current_label = label
			if files_count is not None:
				self.current_files = files_count
			self._render_locked()

	def update_total(self, step=1, label=None):
		with self.lock:
			self.done_parts = min(self.done_parts + step, self.total_parts)
			if label is not None:
				self.current_label = label
			self._render_locked()

	def _render_locked(self):
		ratio = self.done_parts / self.total_parts
		filled = int(self.width * ratio)
		bar = "█" * filled + "-" * (self.width - filled)
		pct = int(ratio * 100)
		elapsed = self._format_elapsed()
		line1 = f"Total    {pct:3d}%|{bar}| {self.done_parts}/{self.total_parts} [{elapsed}]"
		line2 = f"En cours : {self._truncate(self.current_label, 42)} ({self.current_files} fichiers)"
		if self._printed:
			sys.stdout.write("\033[2F")
		sys.stdout.write(f"\r\033[K{line1}\n\r\033[K{line2}\n")
		sys.stdout.flush()
		self._printed = True

	def close(self):
		with self.lock:
			self._render_locked()
		sys.stdout.write("\n")
		sys.stdout.flush()


class FolderReportGenerator:
	def __init__(self):
		self.texts = TEXTS

	def format_size(self, size_bytes):
		units = ["o", "Ko", "Mo", "Go", "To", "Po"]
		if size_bytes == 0:
			return "0.00", units[0]
		value = float(size_bytes)
		for unit in units:
			if value < 1024:
				return f"{value:.2f}", unit
			value /= 1024
		return f"{value:.2f}", units[-1]

	def _read_asset(self, path):
		try:
			return Path(path).read_text(encoding="utf-8")
		except FileNotFoundError:
			print(f"{self.texts['template_missing']} '{path}'")
			return None

	def _split_template(self, template, css, js):
		html = re.sub(r'<link\s+rel=["\']stylesheet["\']\s+href=["\'](?:Template/)?file-report\.css["\']\s*/?>', lambda _: f"<style>\n{css}\n</style>", template)
		html = re.sub(r'<script\s+src=["\'](?:Template/)?file-report\.js["\'](?:\s+defer)?\s*></script>', lambda _: f"<script>\n{js}\n</script>", html)
		html = html.replace("{{DATE}}", datetime.now().strftime("%Y-%m-%d %H:%M:%S"))
		marker = "<!--DATA_STREAM-->"
		if marker in html:
			header, footer = html.split(marker, 1)
			return header, footer
		anchor = "</body>"
		header, footer = html.split(anchor, 1)
		return header, anchor + footer

	def _scan_partition_to_json(self, mountpoint, extensions, json_path, progress=None):
		ext_set = {e.lower().lstrip(".") for e in extensions}
		rows = []
		errors = []
		count = 0
		def walk(current_dir, rel_parts):
			nonlocal count
			if progress is not None and (count == 0 or count % 250 == 0):
				progress.set_current(current_dir, count)
			try:
				with os.scandir(current_dir) as it:
					subdirs = []
					for entry in it:
						try:
							if entry.is_dir(follow_symlinks=False):
								subdirs.append(entry)
							elif entry.is_file(follow_symlinks=False):
								name = entry.name
								base, ext = os.path.splitext(name)
								ext_clean = ext.lstrip(".").lower()
								if ext_set and ext_clean not in ext_set:
									continue
								size = entry.stat(follow_symlinks=False).st_size
								val, unit = self.format_size(size)
								rows.append({"n": base, "e": ext.lstrip("."), "s": size, "t": val, "u": unit, "p": "/".join(rel_parts)})
								count += 1
						except PermissionError:
							errors.append(f"{self.texts['access_denied_folder']}: {entry.path}")
						except FileNotFoundError:
							errors.append(f"{self.texts['path_not_found']}: {entry.path}")
						except Exception as exc:
							errors.append(f"{self.texts['error_folder']} {entry.path}: {exc}")
					for d in subdirs:
						walk(d.path, rel_parts + [d.name])
			except PermissionError:
				errors.append(f"{self.texts['access_denied_folder']}: {current_dir}")
			except FileNotFoundError:
				errors.append(f"{self.texts['path_not_found']}: {current_dir}")
			except Exception as exc:
				errors.append(f"{self.texts['error_folder']} {current_dir}: {exc}")
		try:
			walk(mountpoint, [])
		except PermissionError:
			errors.append(f"{self.texts['access_denied_partition']}: {mountpoint}")
		except Exception as exc:
			errors.append(f"{self.texts['error_partition']} {mountpoint}: {exc}")
		if progress is not None:
			progress.set_current(mountpoint, count)
		Path(json_path).write_text(json.dumps({"mountpoint": mountpoint, "rows": rows, "errors": errors}, ensure_ascii=False, separators=(",", ":")), encoding="utf-8")
		return json_path

	def write_errors(self, errors, output_dir):
		if not errors:
			return
		print(f"\n{self.texts['errors_encountered']:<40} | {len(errors):>10} {self.texts['errors_suffix']}\n")
		os.makedirs(output_dir, exist_ok=True)
		error_path = os.path.join(output_dir, self.texts["errors_file"])
		digits = len(str(len(errors)))
		with open(error_path, "w", encoding="utf-8") as handle:
			handle.write(f"{self.texts['errors_header']}\n")
			handle.write(f"{self.texts['generated_on']} : {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}\n")
			handle.write(f"{self.texts['total_errors']} : {len(errors)}\n\n")
			for index, error in enumerate(errors, 1):
				if ":" in error:
					left, right = error.split(":", 1)
					handle.write(f"{index:0{digits}d}. {left.strip():<40}: {right.strip()}\n")
				else:
					handle.write(f"{index:0{digits}d}. {error}\n")

	def run(self, extensions, output_path, max_workers=4):
		template = self._read_asset(TEMPLATE_HTML_PATH)
		css = self._read_asset(TEMPLATE_CSS_PATH)
		js = self._read_asset(TEMPLATE_JS_PATH)
		if template is None or css is None or js is None:
			return
		header_html, footer_html = self._split_template(template, css, js)
		partitions = [p.mountpoint for p in psutil.disk_partitions(all=False)]
		total_parts = len(partitions)
		out_path = Path(output_path)
		if not out_path.is_absolute() and out_path.parent == Path("."):
			out_path = BASE_DIR / "Output" / out_path
		out_dir = out_path.parent
		out_dir.mkdir(parents=True, exist_ok=True)
		tmp_dir = tempfile.mkdtemp(prefix="folder_report_")
		html_lock = threading.Lock()
		all_errors = []
		all_exts = set()
		bar = DualProgressBar(max(total_parts, 1), width=28)
		try:
			with open(out_path, "w", encoding="utf-8") as out_handle:
				out_handle.write(header_html)
				out_handle.write("\n<script>window.DATA = window.DATA || {};</script>\n")
				with ThreadPoolExecutor(max_workers=min(max_workers, max(total_parts, 1))) as pool:
					futures = {}
					for idx, mountpoint in enumerate(partitions):
						json_path = os.path.join(tmp_dir, f"part_{idx}.json")
						fut = pool.submit(self._scan_partition_to_json, mountpoint, extensions, json_path, bar)
						futures[fut] = (mountpoint, json_path)
					for fut in as_completed(futures):
						mountpoint, json_path = futures[fut]
						payload = {"rows": [], "errors": []}
						try:
							fut.result()
							if os.path.exists(json_path):
								with open(json_path, "r", encoding="utf-8") as jf:
									payload = json.load(jf)
						finally:
							if os.path.exists(json_path):
								try:
									os.remove(json_path)
								except OSError:
									pass
						all_errors.extend(payload.get("errors", []))
						rows = payload.get("rows", [])
						if rows:
							for r in rows:
								if r.get("e"):
									all_exts.add(r["e"].lower())
							js_key = json.dumps(mountpoint, ensure_ascii=False)
							js_rows = json.dumps(rows, ensure_ascii=False, separators=(",", ":")).replace("</", "<\\/")
							with html_lock:
								out_handle.write(f"<script>window.DATA[{js_key}]={js_rows};</script>\n")
								out_handle.flush()
						bar.update_total(1, label=f"Terminé : {mountpoint}")
				ext_json = json.dumps(sorted(all_exts), ensure_ascii=False, separators=(",", ":")).replace("</", "<\\/")
				out_handle.write(f"<script>window.EXTENSIONS={ext_json};if(typeof window.initReport==='function')window.initReport();</script>\n")
				out_handle.write(footer_html)
		finally:
			bar.close()
			shutil.rmtree(tmp_dir, ignore_errors=True)
		size_mb = out_path.stat().st_size / (1024 * 1024)
		print(f"\n{self.texts['report_generated']} : {out_path}  ({size_mb:.2f} MB)")
		gz_path = Path(str(out_path) + ".gz")
		with open(out_path, "rb") as f_in, gzip.open(gz_path, "wb") as f_out:
			shutil.copyfileobj(f_in, f_out)
		size_gz = gz_path.stat().st_size / (1024 * 1024)
		print(f"{self.texts['compressed']} : {gz_path}  ({size_gz:.2f} MB)")
		self.write_errors(all_errors, str(out_dir))
		print(f"ext={','.join(extensions) or '*'} | out={out_path} | errors={len(all_errors)}")

def main():
	try:
		raw_ext = input("ext (empty=all): ").strip()
		extensions = [e.strip().lower().lstrip(".") for e in raw_ext.split(",") if e.strip()]
		generator = FolderReportGenerator()
		default_out = generator.texts["default_output"]
		out = input(f"out ({default_out}): ").strip() or default_out
		generator.run(extensions, out)
	except KeyboardInterrupt:
		print()

if __name__ == "__main__":
	main()
