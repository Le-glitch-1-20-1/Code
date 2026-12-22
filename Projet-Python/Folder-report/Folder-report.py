#!/usr/bin/env python3
"""Scan disk partitions and generate an HTML file report using Template/."""

import gzip
import io
import json
import os
import shutil
import sys
import psutil
from datetime import datetime

if sys.stdout.encoding and sys.stdout.encoding.lower() != "utf-8":
	sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf-8")

TEMPLATE_DIR = os.path.join("Template")
TEMPLATE_HTML_PATH = os.path.join(TEMPLATE_DIR, "file-report.html")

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
	"template_missing": "Error: HTML template file",
	"default_output": "Output/result.html",
}


class TqdmBar:
	"""tqdm-like progress bar in pure Python."""

	def __init__(self, total, desc="", width=30):
		self.total = max(total, 1)
		self.desc = desc
		self.width = width
		self.n = 0
		self.start = datetime.now()

	def _format_elapsed(self):
		sec = int((datetime.now() - self.start).total_seconds())
		mins, secs = divmod(sec, 60)
		return f"{mins:02d}:{secs:02d}"

	def update(self, step=1, desc=None):
		if desc is not None:
			self.desc = desc
		self.n = min(self.n + step, self.total)
		ratio = self.n / self.total
		filled = int(self.width * ratio)
		bar = "█" * filled + "-" * (self.width - filled)
		pct = int(ratio * 100)
		elapsed = self._format_elapsed()
		sys.stdout.write(
			f"\r{self.desc}: {pct:3d}%|{bar}| {self.n}/{self.total} [{elapsed}]"
		)
		sys.stdout.flush()

	def close(self):
		self.update(0)
		sys.stdout.write("\n")
		sys.stdout.flush()


class FolderReportGenerator:
	def __init__(self):
		self.texts = TEXTS

	def format_size(self, size_bytes):
		units = ["B", "KB", "MB", "GB", "TB", "PB"]
		if size_bytes == 0:
			return "0.00", units[0]
		for unit in units:
			if size_bytes < 1024:
				return f"{size_bytes:.2f}", unit
			size_bytes /= 1024
		return f"{size_bytes:.2f}", units[-1]

	def flatten_tree(self, tree, path=""):
		rows = []
		for name, content in tree.items():
			if name == "_files":
				for file_name, size in content:
					base_name, ext = os.path.splitext(file_name)
					ext = ext.lstrip(".")
					value, unit = self.format_size(size)
					rows.append(
						{"n": base_name, "e": ext, "t": value, "u": unit, "p": path}
					)
			else:
				sub_path = f"{path}/{name}" if path else name
				rows += self.flatten_tree(content, sub_path)
		return rows

	def extract_extensions(self, rows):
		return sorted({item["e"] for item in rows if item["e"]})

	def scan(self, extensions):
		partitions = psutil.disk_partitions(all=False)
		results = {}
		errors = []

		part_bar = TqdmBar(len(partitions), desc="Partitions", width=28)

		for partition in partitions:
			mountpoint = partition.mountpoint
			results[mountpoint] = {}
			part_bar.update(0, desc=f"{self.texts['scanning']} {mountpoint}")

			try:
				folders_list = []
				for root, dirs, files in os.walk(mountpoint, onerror=lambda e: None):
					folders_list.append((root, files))

				total_folders = len(folders_list)
				print(
					f"\n{self.texts['scanning']} {mountpoint:<35} | {total_folders:>8} {self.texts['folders']}"
				)

				scan_bar = TqdmBar(total_folders, desc="Folders", width=28)
				for folder, files in folders_list:
					try:
						filtered_files = [
							(f, os.path.getsize(os.path.join(folder, f)))
							for f in files
							if not extensions
							or os.path.splitext(f)[1].lower().lstrip(".") in extensions
						]
						if filtered_files:
							sub_tree = results.setdefault(mountpoint, {})
							sub_paths = (
								folder[len(mountpoint) :].strip(os.sep).split(os.sep)
							)
							for sub_folder in sub_paths:
								if sub_folder:
									sub_tree = sub_tree.setdefault(sub_folder, {})
							sub_tree["_files"] = filtered_files
					except PermissionError:
						errors.append(f"{self.texts['access_denied_folder']}: {folder}")
					except FileNotFoundError:
						errors.append(f"{self.texts['path_not_found']}: {folder}")
					except Exception as exc:
						errors.append(f"{self.texts['error_folder']} {folder}: {exc}")
					scan_bar.update(1)
				scan_bar.close()

			except PermissionError:
				errors.append(f"{self.texts['access_denied_partition']}: {mountpoint}")
			except Exception as exc:
				errors.append(f"{self.texts['error_partition']} {mountpoint}: {exc}")

			part_bar.update(1)

		part_bar.close()
		return results, errors

	def build_html(self, results):
		try:
			with open(TEMPLATE_HTML_PATH, "r", encoding="utf-8") as handle:
				template = handle.read()
		except FileNotFoundError:
			print(f"{self.texts['template_missing']} '{TEMPLATE_HTML_PATH}'")
			return None

		partitions_data = {}
		for mountpoint, content in results.items():
			partitions_data[mountpoint] = self.flatten_tree(content)

		all_rows = [item for rows in partitions_data.values() for item in rows]
		available_extensions = self.extract_extensions(all_rows)

		json_data = json.dumps(
			partitions_data, ensure_ascii=False, separators=(",", ":")
		)
		extensions_json = json.dumps(
			available_extensions, ensure_ascii=False, separators=(",", ":")
		)

		html = template.replace("{{DATE}}", datetime.now().strftime("%Y-%m-%d %H:%M:%S"))
		html = html.replace("{{DATA_JSON}}", json_data)
		html = html.replace("{{EXTENSIONS_JSON}}", extensions_json)
		return html

	def write_report(self, html, output_path):
		with open(output_path, "w", encoding="utf-8") as handle:
			handle.write(html)
		size_mb = os.path.getsize(output_path) / (1024 * 1024)
		print(f"\n{self.texts['report_generated']} : {output_path}  ({size_mb:.2f} MB)")

		gz_path = output_path + ".gz"
		with open(output_path, "rb") as f_in, gzip.open(gz_path, "wb") as f_out:
			shutil.copyfileobj(f_in, f_out)
		size_gz = os.path.getsize(gz_path) / (1024 * 1024)
		print(f"{self.texts['compressed']} : {gz_path}  ({size_gz:.2f} MB)")

	def write_errors(self, errors, output_dir):
		if not errors:
			return
		print(
			f"\n{self.texts['errors_encountered']:<40} | {len(errors):>10} {self.texts['errors_suffix']}\n"
		)
		os.makedirs(output_dir, exist_ok=True)
		error_path = os.path.join(output_dir, self.texts["errors_file"])
		digits = len(str(len(errors)))
		with open(error_path, "w", encoding="utf-8") as handle:
			handle.write(f"{self.texts['errors_header']}\n")
			handle.write(
				f"{self.texts['generated_on']} : {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}\n"
			)
			handle.write(f"{self.texts['total_errors']} : {len(errors)}\n\n")
			for index, error in enumerate(errors, 1):
				if ":" in error:
					left, right = error.split(":", 1)
					handle.write(f"{index:0{digits}d}. {left.strip():<40}: {right.strip()}\n")
				else:
					handle.write(f"{index:0{digits}d}. {error}\n")

	def run(self, extensions, output_path):
		results, errors = self.scan(extensions)

		bar = TqdmBar(2, desc="HTML", width=28)
		html = self.build_html(results)
		bar.update(1, desc="Write")
		if html is not None:
			self.write_report(html, output_path)
		bar.update(1, desc="Done")
		bar.close()

		self.write_errors(errors, "Output")
		if html is None:
			return

		print(f"ext={','.join(extensions) or '*'} | out={output_path} | errors={len(errors)}")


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
