#!/usr/bin/env python3

from concurrent.futures import ThreadPoolExecutor, as_completed
import gzip
import io
import json
import os
import re
import shutil
import sys
import tempfile
import threading
from datetime import datetime
import psutil

if sys.stdout.encoding and sys.stdout.encoding.lower() != "utf-8":
	sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf-8")

TEMPLATE_DIR = os.path.join("Template")
TEMPLATE_HTML_PATH = os.path.join(TEMPLATE_DIR, "file-report.html")
TEMPLATE_CSS_PATH = os.path.join(TEMPLATE_DIR, "file-report.css")
TEMPLATE_JS_PATH = os.path.join(TEMPLATE_DIR, "file-report.js")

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


class TqdmBar:
	def __init__(self, total, desc="", width=28, flush_every=1):
		self.total = max(total, 1)
		self.desc = desc
		self.width = width
		self.flush_every = max(flush_every, 1)
		self.n = 0
		self.start = datetime.now()

	def _format_elapsed(self):
		sec = int((datetime.now() - self.start).total_seconds())
		mins, secs = divmod(sec, 60)
		return f"{mins:02d}:{secs:02d}"

	def _truncate_desc(self, max_len=36):
		if len(self.desc) <= max_len:
			return f"{self.desc:<{max_len}}"
		return "…" + self.desc[-(max_len - 1):]

	def update(self, step=1, desc=None, force=False):
		if desc is not None:
			self.desc = desc
		self.n = min(self.n + step, self.total)
		if not force and self.n < self.total and (self.n % self.flush_every != 0):
			return
		ratio = self.n / self.total
		filled = int(self.width * ratio)
		bar = "█" * filled + "-" * (self.width - filled)
		pct = int(ratio * 100)
		elapsed = self._format_elapsed()
		label = self._truncate_desc()
		sys.stdout.write(f"\r\033[K{label} {pct:3d}%|{bar}| {self.n}/{self.total} [{elapsed}]")
		sys.stdout.flush()

	def close(self):
		self.update(0, force=True)
		sys.stdout.write("\n")
		sys.stdout.flush()


class FolderReportGenerator:
	def __init__(self):
		self.texts = TEXTS

	def format_size(self, size_bytes):
		units = ["o", "Ko", "Mo", "Go", "To", "Po"]
		if size_bytes == 0:
			return "0.00", units[0]
		for unit in units:
			if size_bytes < 1024:
				return f"{size_bytes:.2f}", unit
			size_bytes /= 1024
		return f"{size_bytes:.2f}", units[-1]

	def _read_asset(self, path):
		try:
			with open(path, "r", encoding="utf-8") as handle:
				return handle.read()
		except FileNotFoundError:
			print(f"{self.texts['template_missing']} '{path}'")
			return None

	def _split_template(self, template, css, js):
		html = re.sub(
			r'<link\s+rel=["\']stylesheet["\']\s+href=["\'](?:Template/)?file-report\.css["\']\s*/?>',
			lambda _: f"<style>\n{css}\n</style>",
			template,
		)
		html = re.sub(
			r'<script\s+src=["\'](?:Template/)?file-report\.js["\'](?:\s+defer)?\s*></script>',
			lambda _: f"<script>\n{js}\n</script>",
			html,
		)
		html = html.replace("{{DATE}}", datetime.now().strftime("%Y-%m-%d %H:%M:%S"))
		marker = "<!--DATA_STREAM-->"
		if marker in html:
			header, footer = html.split(marker, 1)
			return header, footer
		anchor = "</body>"
		header, footer = html.split(anchor, 1)
		return header, anchor + footer

	def _scan_partition_to_json(self, mountpoint, extensions, json_path):
		ext_set = {e.lower().lstrip(".") for e in extensions}
		rows = []
		errors = []

		def walk(current_dir, rel_parts):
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
								rows.append({
									"n": base,
									"e": ext.lstrip("."),
									"t": val,
									"u": unit,
									"p": "/".join(rel_parts),
								})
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

		with open(json_path, "w", encoding="utf-8") as handle:
			json.dump(
				{"mountpoint": mountpoint, "rows": rows, "errors": errors},
				handle,
				ensure_ascii=False,
				separators=(",", ":"),
			)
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

		out_dir = os.path.dirname(output_path) or "Output"
		os.makedirs(out_dir, exist_ok=True)

		tmp_dir = tempfile.mkdtemp(prefix="folder_report_")
		html_lock = threading.Lock()
		all_errors = []
		all_exts = set()
		bar = TqdmBar(max(total_parts, 1), desc="Partitions", width=28, flush_every=1)

		try:
			with open(output_path, "w", encoding="utf-8") as out_handle:
				out_handle.write(header_html)
				out_handle.write("\n<script>window.DATA = window.DATA || {};</script>\n")

				with ThreadPoolExecutor(max_workers=min(max_workers, max(total_parts, 1))) as pool:
					futures = {}
					for idx, mountpoint in enumerate(partitions):
						json_path = os.path.join(tmp_dir, f"part_{idx}.json")
						fut = pool.submit(self._scan_partition_to_json, mountpoint, extensions, json_path)
						futures[fut] = (mountpoint, json_path)

					for fut in as_completed(futures):
						mountpoint, json_path = futures[fut]
						try:
							fut.result()
							with open(json_path, "r", encoding="utf-8") as jf:
								payload = json.load(jf)
						finally:
							if os.path.exists(json_path):
								os.remove(json_path)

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

						bar.update(1, desc=mountpoint, force=True)

				ext_json = json.dumps(sorted(all_exts), ensure_ascii=False, separators=(",", ":")).replace("</", "<\\/")
				out_handle.write(f"<script>window.EXTENSIONS={ext_json};if(typeof window.initReport==='function')window.initReport();</script>\n")
				out_handle.write(footer_html)
		finally:
			bar.close()
			try:
				os.rmdir(tmp_dir)
			except OSError:
				pass

		size_mb = os.path.getsize(output_path) / (1024 * 1024)
		print(f"\n{self.texts['report_generated']} : {output_path}  ({size_mb:.2f} MB)")
		gz_path = output_path + ".gz"
		with open(output_path, "rb") as f_in, gzip.open(gz_path, "wb") as f_out:
			shutil.copyfileobj(f_in, f_out)
		size_gz = os.path.getsize(gz_path) / (1024 * 1024)
		print(f"{self.texts['compressed']} : {gz_path}  ({size_gz:.2f} MB)")

		self.write_errors(all_errors, out_dir)
		print(f"ext={','.join(extensions) or '*'} | out={output_path} | errors={len(all_errors)}")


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
