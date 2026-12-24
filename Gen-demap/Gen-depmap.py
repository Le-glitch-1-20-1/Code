#!/usr/bin/env python3
"""Générateur de carte de dépendances interactive pour projets C / C++."""

import colorsys
import io
import json
import os
import re
import shutil
import sys

if hasattr(sys.stdout, "encoding") and sys.stdout.encoding and sys.stdout.encoding.lower() != "utf-8":
	sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf-8")

SCRIPT_DIR: str = os.path.dirname(os.path.abspath(__file__))
TEMPLATE_DIR: str = os.path.join(SCRIPT_DIR, "Template")
TEMPLATE_PATH: str = os.path.join(TEMPLATE_DIR, "depmap.html")
OUTPUT_DIR: str = os.path.join(SCRIPT_DIR, "Output")

DEFAULT_EXTENSIONS: set[str] = {".c", ".h", ".cpp", ".cc", ".cxx", ".hpp", ".hh", ".hxx"}
HEADER_EXTENSIONS: set[str] = {".h", ".hpp", ".hh", ".hxx"}
SKIP_KEYWORDS: set[str] = {
	"if", "while", "for", "switch", "return", "sizeof", "typedef", "else", "do", "catch"
}

NODE_W: int = 200
NODE_H: int = 42
NODE_GAP: int = 30
GRID_X: int = NODE_W + NODE_GAP
GRID_Y: int = NODE_H + NODE_GAP
COLS: int = 6
ROW_GAP: int = 2

FUNC_START_RE = re.compile(
	r'^(?:(?:static|inline|virtual|explicit|constexpr|void|int|bool|float|double|char|short|long|const|unsigned|signed|size_t|auto|[A-Za-z_]\w*(?:::\w+)?)\s+\*?)+(\w+)\s*\('
)
STATIC_DEF_RE = re.compile(r'^\s*(?:inline\s+|constexpr\s+)?static\b[^;]*?\b(\w+)\s*\(')
CALL_RE = re.compile(r'\b(\w+)\s*\(')


class DependencyMapGenerator:
	"""Analyse un dossier source et injecte le graphe dans le template HTML."""

	def scan_files(self, src_dir, extensions, recursive):
		found = {}
		walker = os.walk(src_dir) if recursive else [(src_dir, [], os.listdir(src_dir))]
		dupes = []
		for root, _dirs, filenames in walker:
			for fn in filenames:
				if os.path.splitext(fn)[1] not in extensions:
					continue
				full = os.path.join(root, fn)
				if fn in found and found[fn] != full:
					dupes.append(fn)
				found[fn] = full
		if dupes:
			print(
				f"{len(set(dupes))} nom(s) de fichier en doublon dans l'arborescence "
				"(seul le dernier trouvé est gardé, les #include locaux peuvent devenir ambigus) :"
			)
			for d in sorted(set(dupes)):
				print(f"   - {d}")
		files = sorted(
			found.keys(),
			key=lambda f: (0 if os.path.splitext(f)[1] in HEADER_EXTENSIONS else 1, f),
		)
		return files, found

	def build_nodes(self, files, path_of, overrides):
		nodes = {}
		for f in files:
			path = path_of[f]
			is_header = os.path.splitext(f)[1] in HEADER_EXTENSIONS
			incs = get_includes(path)
			if is_header:
				funcs = get_declared_funcs(path)
				static_funcs = []
				declared = funcs
			else:
				funcs = get_defined_funcs(path)
				static_funcs = get_static_funcs(path)
				declared = []
			nodes[f] = {
				"group": get_group(f, overrides),
				"funcs": funcs,
				"static_funcs": static_funcs,
				"includes": incs,
				"is_header": is_header,
				"declared": declared,
			}
		return nodes

	def compute_func_defined_in(self, nodes):
		func_defined_in = {}
		for f, info in nodes.items():
			if not info["is_header"]:
				for fn in info["funcs"]:
					func_defined_in.setdefault(fn, []).append(f)
		return func_defined_in

	def build_edges(self, nodes, path_of, func_defined_in):
		edges = []
		added_edges = set()

		def add_edge(src, tgt, etype, fns=None, count=0, pairs=None):
			key = (src, tgt, etype)
			if key in added_edges:
				for e in edges:
					if e["src"] == src and e["tgt"] == tgt and e["type"] == etype:
						if fns:
							for fn in fns:
								if fn not in e["fns"]:
									e["fns"].append(fn)
									e["count"] += 1
						if pairs:
							e.setdefault("pairs", []).extend(pairs)
				return
			added_edges.add(key)
			edge = {"src": src, "tgt": tgt, "type": etype, "fns": fns or [], "count": count}
			if pairs is not None:
				edge["pairs"] = pairs
			edges.append(edge)

		for f, info in nodes.items():
			for inc in info["includes"]:
				inc_base = os.path.basename(inc)
				if inc_base in nodes:
					etype = "h_includes_h" if info["is_header"] else "include"
					add_edge(f, inc_base, etype)

		for f, info in nodes.items():
			if info["is_header"]:
				continue
			callee_callers = get_calls_with_caller(path_of[f])
			tgt_pairs = {}
			for callee, callers in callee_callers.items():
				for tgt in func_defined_in.get(callee, []):
					if tgt != f:
						for caller in callers:
							tgt_pairs.setdefault(tgt, []).append((caller, callee))
			for tgt, pair_list in tgt_pairs.items():
				seen = {}
				for caller, callee in pair_list:
					seen.setdefault(callee, set()).add(caller)
				fns = list(seen.keys())
				pairs = [
					{
						"caller": caller,
						"callee": callee,
						"callee_defined_in": func_defined_in.get(callee, []),
						"callee_multi_def": len(func_defined_in.get(callee, [])) > 1,
					}
					for callee, callers in seen.items()
					for caller in sorted(callers)
				]
				add_edge(f, tgt, "call", fns, len(pairs), pairs)

		for f, info in nodes.items():
			if info["is_header"]:
				continue
			defined = set(info["funcs"])
			for inc in info["includes"]:
				inc_base = os.path.basename(inc)
				if inc_base in nodes and nodes[inc_base]["is_header"]:
					impl = list(defined & set(nodes[inc_base]["declared"]))
					if impl:
						add_edge(f, inc_base, "implements", impl, len(impl))

		return edges

	def build_colors(self, groups):
		others = sorted(g for g in groups if g not in ("main", "other"))
		colors = {}
		n = max(len(others), 1)
		for i, g in enumerate(others):
			hue = i * 360.0 / n
			colors[g] = {
				"bg": hsl_to_hex(hue, 0.55, 0.88),
				"border": hsl_to_hex(hue, 0.55, 0.46),
				"text": hsl_to_hex(hue, 0.60, 0.28),
			}
		if "main" in groups:
			colors["main"] = {"bg": "#f0f0f0", "border": "#888888", "text": "#333333"}
		colors["other"] = {"bg": "#f5f5f5", "border": "#aaaaaa", "text": "#444444"}
		return colors

	def compute_layout(self, nodes):
		all_groups = {info["group"] for info in nodes.values()}
		groups_order = []
		if "main" in all_groups:
			groups_order.append("main")
		groups_order += sorted(g for g in all_groups if g not in ("main", "other"))
		if "other" in all_groups:
			groups_order.append("other")

		group_nodes = {g: [] for g in groups_order}
		for f in sorted(
			nodes.keys(),
			key=lambda f: (0 if os.path.splitext(f)[1] in HEADER_EXTENSIONS else 1, f),
		):
			group_nodes.setdefault(nodes[f]["group"], []).append(f)

		init_pos = {}
		row_start = 1
		for g in groups_order:
			gn = group_nodes.get(g, [])
			if not gn:
				continue
			for i, f in enumerate(gn):
				col = (i % COLS) + 1
				row = row_start + (i // COLS)
				init_pos[f] = {"x": col * GRID_X, "y": row * GRID_Y}
			rows_used = (len(gn) - 1) // COLS + 1
			row_start += rows_used + ROW_GAP

		colors = self.build_colors(all_groups)
		return init_pos, colors

	def inject_html(self, output_path, title, subtitle, nodes, edges, colors, positions, backup):
		os.makedirs(os.path.dirname(os.path.abspath(output_path)), exist_ok=True)
		if not os.path.isfile(output_path):
			if not os.path.isfile(TEMPLATE_PATH):
				print(f"Erreur : ni {output_path} ni le template {TEMPLATE_PATH} n'existent.")
				print("Le dossier Template/ (avec depmap.html, depmap.css, depmap.js) doit être livré à côté de ce script.")
				return False
			shutil.copyfile(TEMPLATE_PATH, output_path)
			print(f"-> Nouveau fichier créé depuis le template : {output_path}")

		with open(output_path, encoding="utf-8") as f:
			original_html = f.read()

		if backup:
			backup_path = output_path + ".bak"
			try:
				with open(backup_path, "w", encoding="utf-8") as f:
					f.write(original_html)
				print(f"-> Sauvegarde créée : {backup_path}")
			except OSError:
				print(f"Impossible de créer la sauvegarde {backup_path}")

		html = original_html
		subs = [
			(r'const PROJECT_TITLE\s*=\s*".*?";', f'const PROJECT_TITLE = {json.dumps(title, ensure_ascii=False)};'),
			(r'const PROJECT_SUBTITLE\s*=\s*".*?";', f'const PROJECT_SUBTITLE = {json.dumps(subtitle, ensure_ascii=False)};'),
			(r'const NODES_DATA = \{.*?\};', f'const NODES_DATA = {json.dumps(nodes, ensure_ascii=False)};'),
			(r'const EDGES_DATA = \[.*?\];', f'const EDGES_DATA = {json.dumps(edges, ensure_ascii=False)};'),
			(r'const COLORS\s*=\s*\{.*?\};', f'const COLORS = {json.dumps(colors, ensure_ascii=False)};'),
			(r'const INIT_POS\s*=\s*\{.*?\};', f'const INIT_POS = {json.dumps(positions, ensure_ascii=False)};'),
		]

		missing = []
		for pattern, replacement in subs:
			html, count = re.subn(pattern, replacement, html, count=1, flags=re.DOTALL)
			if count == 0:
				missing.append(pattern)

		if missing:
			print(f"Erreur : bloc(s) introuvable(s) dans {output_path} :")
			for m in missing:
				print(f"   - {m}")
			print("Le fichier HTML n'a pas été modifié — vérifie que le template contient bien ces déclarations 'const'.")
			return False

		with open(output_path, "w", encoding="utf-8") as f:
			f.write(html)

		return True

	def print_consistency_report(self, nodes, func_defined_in):
		multi_def = {fn: fs for fn, fs in func_defined_in.items() if len(fs) > 1}
		if multi_def:
			print(f"\n{len(multi_def)} fonction(s) définie(s) dans plusieurs fichiers (résolution d'appel ambiguë) :")
			for fn, fs in sorted(multi_def.items()):
				print(f"   - {fn}() -> {', '.join(fs)}")

		empty_c = [f for f, info in nodes.items() if not info["is_header"] and not info["funcs"]]
		if empty_c:
			print(f"\n{len(empty_c)} fichier(s) source sans fonction détectée (vérifier le style des signatures) :")
			for f in empty_c:
				print(f"   - {f}")

	def run(self, config):
		src = config["src"]
		output = config["output"]

		if not os.path.isdir(src):
			print(f"Erreur : dossier source introuvable : {src}")
			sys.exit(1)

		extensions = DEFAULT_EXTENSIONS
		if config.get("ext"):
			extensions = {e if e.startswith(".") else "." + e for e in config["ext"].split(",")}

		overrides = load_group_overrides(config.get("groups"))

		print("=== Génération de la carte de dépendances ===\n")

		files, path_of = self.scan_files(src, extensions, config.get("recursive", True))
		if not files:
			print(f"Erreur : aucun fichier ({', '.join(sorted(extensions))}) trouvé dans {src}")
			sys.exit(1)

		nodes = self.build_nodes(files, path_of, overrides)
		func_defined_in = self.compute_func_defined_in(nodes)
		edges = self.build_edges(nodes, path_of, func_defined_in)
		positions, colors = self.compute_layout(nodes)

		title = config.get("title") or os.path.basename(os.path.abspath(src).rstrip(os.sep))
		n_c_files = sum(1 for i in nodes.values() if not i["is_header"])
		subtitle = f"{os.path.abspath(src)} · {len(nodes)} fichiers ({n_c_files} .c) · {len(edges)} liens"

		ok = self.inject_html(
			output, title, subtitle, nodes, edges, colors, positions, config.get("backup", False)
		)
		if not ok:
			sys.exit(1)

		all_groups = {info["group"] for info in nodes.values()}

		print()
		print("[OK] Carte générée avec succès")
		print(f"  Nœuds          : {len(nodes)}")
		print(f"  Arêtes         : {len(edges)}")
		print(f"  Groupes        : {len(all_groups)}")
		print(f"  Sortie         : {output}")
		print(f"  Sauvegarde .bak: {'oui' if config.get('backup') else 'non'}")

		self.print_consistency_report(nodes, func_defined_in)


def hsl_to_hex(h, s, l):
	r, g, b = colorsys.hls_to_rgb((h % 360) / 360.0, l, s)
	return f"#{round(r * 255):02x}{round(g * 255):02x}{round(b * 255):02x}"


def load_group_overrides(path):
	if not path:
		return {}
	with open(path, encoding="utf-8") as f:
		return json.load(f)


def auto_group(name):
	n = os.path.splitext(name)[0]
	n = re.sub(r"[-_]\d+$", "", n)
	n = re.split(r"[_\-]", n, maxsplit=1)[0].strip()
	return n.lower() if n else "other"


def get_group(name, overrides):
	stem = os.path.splitext(name)[0]
	for key, group in overrides.items():
		if stem == key or stem.startswith(key) or re.match(key, stem):
			return group
	return auto_group(name)


def strip_comments(src):
	src = re.sub(r"//[^\n]*", "", src)
	src = re.sub(r"/\*.*?\*/", "", src, flags=re.DOTALL)
	src = re.sub(r'"[^"]*"', '""', src)
	return src


def _read_stripped_lines(path):
	with open(path, encoding="utf-8", errors="replace") as f:
		return strip_comments(f.read()).split("\n")


def get_includes(path):
	incs = []
	with open(path, encoding="utf-8", errors="replace") as f:
		for line in f:
			m = re.match(r'\s*#\s*include\s+"([^"]+)"', line)
			if m:
				incs.append(m.group(1))
	return incs


def get_defined_funcs(path):
	lines = _read_stripped_lines(path)
	funcs = []
	for i, raw_line in enumerate(lines):
		m = FUNC_START_RE.match(raw_line.strip())
		if not m:
			continue
		fn = m.group(1)
		if fn in SKIP_KEYWORDS or fn.startswith("_"):
			continue
		found_open = False
		found_semi = False
		for chunk in (lines[j].strip() for j in range(i, min(i + 20, len(lines)))):
			if "{" in chunk:
				found_open = True
				break
			if ";" in chunk:
				found_semi = True
				break
		if found_open and not found_semi:
			funcs.append(fn)
	return list(dict.fromkeys(funcs))


def get_static_funcs(path):
	lines = _read_stripped_lines(path)
	statics = []
	for i, raw_line in enumerate(lines):
		m = STATIC_DEF_RE.match(raw_line.strip())
		if not m:
			continue
		fn = m.group(1)
		if fn in SKIP_KEYWORDS or fn.startswith("_"):
			continue
		window = "\n".join(lines[i : min(i + 20, len(lines))])
		if "{" in window and ";" not in window.split("{", 1)[0]:
			statics.append(fn)
	return list(dict.fromkeys(statics))


def get_declared_funcs(path):
	funcs = []
	for raw_line in _read_stripped_lines(path):
		line = raw_line.strip()
		if not (";" in line and "(" in line):
			continue
		m = FUNC_START_RE.match(line)
		if m:
			fn = m.group(1)
			if fn not in SKIP_KEYWORDS and not fn.startswith("_"):
				funcs.append(fn)
	return list(dict.fromkeys(funcs))


def get_calls_with_caller(path):
	lines = _read_stripped_lines(path)
	result = {}
	current_func = None
	brace_depth = 0
	for raw_line in lines:
		s = raw_line.strip()
		if brace_depth == 0:
			m = FUNC_START_RE.match(s)
			if m:
				fn = m.group(1)
				if fn not in SKIP_KEYWORDS and not fn.startswith("_"):
					current_func = fn
			brace_depth += s.count("{") - s.count("}")
			continue
		brace_depth += s.count("{") - s.count("}")
		if current_func:
			for m in CALL_RE.finditer(s):
				callee = m.group(1)
				if callee not in SKIP_KEYWORDS and not callee.startswith("_"):
					result.setdefault(callee, set()).add(current_func)
		if brace_depth <= 0:
			brace_depth = 0
			current_func = None
	return result


def interactive_form(defaults):
	print("=== Configuration de la carte de dépendances ===\n")

	src = input(f"Dossier contenant les fichiers .c et .h [{defaults.get('src') or ''}]: ").strip() or defaults.get("src") or ""
	if not src or not os.path.isdir(src):
		print("Dossier invalide ou annulé.")
		sys.exit(0)

	output = os.path.join(OUTPUT_DIR, "Dependency_map.html")
	title = input(f"Titre du projet [{defaults.get('title') or ''}]: ").strip()

	default_ext = defaults.get("ext") or ",".join(sorted(DEFAULT_EXTENSIONS))
	ext = input(f"Extensions à scanner [{default_ext}]: ").strip() or default_ext

	groups = input(f"Fichier JSON de groupes (optionnel) [{defaults.get('groups') or ''}]: ").strip()
	if groups and not os.path.isfile(groups):
		print("Fichier de groupes introuvable.")
		sys.exit(1)

	rec_default = "o" if defaults.get("recursive", True) else "n"
	rec_in = input(f"Scanner les sous-dossiers récursivement ? (o/n) [{rec_default}]: ").strip().lower()
	recursive = True if not rec_in else rec_in in ("o", "oui", "y", "yes")

	bak_default = "o" if defaults.get("backup", False) else "n"
	bak_in = input(f"Créer un fichier de sauvegarde .bak ? (o/n) [{bak_default}]: ").strip().lower()
	backup = False if not bak_in else bak_in in ("o", "oui", "y", "yes")

	print()
	print("--- Résumé de la configuration ---")
	print(f"  Dossier source  : {src}")
	print(f"  Fichier sortie  : {output} (fixe)")
	print(f"  Titre           : {title or '(auto)'}")
	print(f"  Extensions      : {ext}")
	print(f"  Groupes JSON    : {groups or '(aucun)'}")
	print(f"  Récursif        : {'oui' if recursive else 'non'}")
	print(f"  Sauvegarde .bak : {'oui' if backup else 'non'}")

	confirm = input("Lancer la génération ? (O/n) ").strip().lower()
	if confirm in ("n", "non", "no"):
		print("Annulé.")
		sys.exit(0)

	defaults.update({
		"src": src,
		"output": output,
		"title": title or None,
		"ext": ext,
		"groups": groups or None,
		"recursive": recursive,
		"backup": backup,
	})
	return defaults


def main():
	config = interactive_form({"recursive": True, "backup": False})
	generator = DependencyMapGenerator()
	generator.run(config)


if __name__ == "__main__":
	main()
