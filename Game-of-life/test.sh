#!/usr/bin/env sh

set -eu

dirs_override=""

while [ "$#" -gt 0 ]; do
	case "$1" in
		-d) dirs_override="$2"; shift 2 ;;
		--) shift; break ;;
		-*) echo "Usage: $0 [-d \"dir1 dir2\"]" >&2; exit 1 ;;
		*) echo "Usage: $0 [-d \"dir1 dir2\"]" >&2; exit 1 ;;
	esac
done

dirs="${dirs_override:-src fi}"

existing_dirs=""
for d in $dirs; do
	[ -d "$d" ] && existing_dirs="$existing_dirs $d"
done
[ -n "$existing_dirs" ] || { echo "Aucun dossier valide trouvé parmi: $dirs" >&2; exit 1; }

tmp_defs=$(mktemp)
tmp_refs=$(mktemp)
trap 'rm -f "$tmp_defs" "$tmp_refs"' EXIT

# 1) Définitions de fonctions dans les .c : func \t static|global \t file \t line \t sig
# shellcheck disable=SC2086
find $existing_dirs -type f -name '*.c' -exec awk '
	function count_char(s, ch,    i, c, n) {
		c = 0; n = length(s)
		for (i = 1; i <= n; i++) if (substr(s, i, 1) == ch) c++
		return c
	}
	function norm_ws(s) {
		gsub(/^[[:space:]]+|[[:space:]]+$/, "", s)
		gsub(/[[:space:]]+/, " ", s)
		return s
	}
	function extract_name(sig,    s, tmp) {
		s = sig
		sub(/\(.*/, "", s)
		sub(/[[:space:]]*$/, "", s)
		if (match(s, /[A-Za-z_][A-Za-z0-9_]*$/)) {
			tmp = substr(s, RSTART, RLENGTH)
			if (tmp ~ /^(if|for|while|switch|return|sizeof|typeof|__typeof__)$/)
				return ""
			return tmp
		}
		return ""
	}
	function emit_def(sig, line_no,    fn, kind) {
		sig = norm_ws(sig)
		fn = extract_name(sig)
		if (fn == "") return
		kind = (sig ~ /(^|[[:space:]])static([[:space:]]|$)/) ? "static" : "global"
		printf "%s\t%s\t%s\t%d\t%s\n", fn, kind, FILENAME, line_no, sig
	}

	BEGIN { state = "idle"; depth = 0; brace_depth = 0; sig_buf = ""; sig_line = 0 }
	FNR == 1 { state = "idle"; depth = 0; brace_depth = 0; sig_buf = ""; sig_line = 0 }

	{
		line = $0
		sub(/\r$/, "", line)
		sub(/\/\/.*/, "", line)

		if (in_block) {
			if (match(line, /\*\//)) {
				line = substr(line, RSTART + RLENGTH)
				in_block = 0
			} else {
				next
			}
		}
		while (match(line, /\/\*[^*]*\*+([^/*][^*]*\*+)*\//)) {
			line = substr(line, 1, RSTART - 1) " " substr(line, RSTART + RLENGTH)
		}
		if (match(line, /\/\*/)) {
			line = substr(line, 1, RSTART - 1)
			in_block = 1
		}

		if (brace_depth > 0) {
			brace_depth += count_char(line, "{") - count_char(line, "}")
			if (brace_depth < 0) brace_depth = 0
			next
		}

		if (state == "idle") {
			if (line ~ /^[[:space:]]*#/ || line ~ /^[[:space:]]*$/) next
			if (line ~ /[A-Za-z_][A-Za-z0-9_]*[[:space:]]*\(/) {
				sig_line = FNR
				sig_buf = line
				depth = count_char(line, "(") - count_char(line, ")")
				if (depth <= 0) {
					if (line ~ /\{/) {
						emit_def(sig_buf, sig_line)
						brace_depth += count_char(line, "{") - count_char(line, "}")
						sig_buf = ""; state = "idle"
					} else if (line ~ /;[[:space:]]*$/) {
						sig_buf = ""; state = "idle"
					} else {
						state = "wait_body"
					}
				} else {
					state = "in_params"
				}
			}
		} else if (state == "in_params") {
			sig_buf = sig_buf " " line
			depth += count_char(line, "(") - count_char(line, ")")
			if (depth <= 0) {
				if (line ~ /\{/) {
					emit_def(sig_buf, sig_line)
					brace_depth += count_char(line, "{") - count_char(line, "}")
					sig_buf = ""; state = "idle"
				} else if (line ~ /;/) {
					sig_buf = ""; state = "idle"
				} else {
					state = "wait_body"
				}
			}
		} else if (state == "wait_body") {
			if (line ~ /\{/) {
				sig_buf = sig_buf " " line
				emit_def(sig_buf, sig_line)
				brace_depth += count_char(line, "{") - count_char(line, "}")
				sig_buf = ""; state = "idle"
			} else if (line ~ /;/) {
				sig_buf = ""; state = "idle"
			} else if (line ~ /^[[:space:]]*#/) {
				# ignore directive
			} else {
				sig_buf = sig_buf " " line
			}
		}
	}
' {} + | sort -u > "$tmp_defs"

[ -s "$tmp_defs" ] || { echo "Aucune définition de fonction détectée." >&2; exit 0; }

# 2) Occurrences d'identifiants uniquement dans les .c : identifiant \t fichier
# shellcheck disable=SC2086
find $existing_dirs -type f -name '*.c' -exec awk '
	{
		line = $0
		sub(/\r$/, "", line)
		gsub(/\/\/.*/, "", line)
		while (match(line, /[A-Za-z_][A-Za-z0-9_]*/)) {
			tok = substr(line, RSTART, RLENGTH)
			seen[tok SUBSEP FILENAME] = 1
			line = substr(line, RSTART + RLENGTH)
		}
	}
	END {
		for (k in seen) {
			split(k, parts, SUBSEP)
			printf "%s\t%s\n", parts[1], parts[2]
		}
	}
' {} + | sort -u > "$tmp_refs"

# 3) Vérifications demandées
awk -F '\t' '
	NR == FNR {
		ref_files[$1] = (ref_files[$1] == "" ? $2 : ref_files[$1] ", " $2)
		ref_count[$1]++
		next
	}
	{
		fn = $1; kind = $2; file = $3; line = $4; sig = $5
		def_count[fn]++
		def_kind[fn, def_count[fn]] = kind
		def_file[fn, def_count[fn]] = file
		def_line[fn, def_count[fn]] = line
		def_sig[fn, def_count[fn]] = sig
	}
	END {
		warnings = 0
		for (fn in def_count) {
			for (i = 1; i <= def_count[fn]; i++) {
				kind = def_kind[fn, i]
				file = def_file[fn, i]
				line = def_line[fn, i]
				sig  = def_sig[fn, i]
				cnt  = ref_count[fn] + 0

				if (kind == "static") {
					if (cnt > 1) {
						warnings++
						printf "[STATIC MULTI-FICHIERS] %s\n  Définie : %s:%d (%s)\n  Présente dans (%d) : %s\n\n",
							fn, file, line, sig, cnt, ref_files[fn]
					}
				} else {
					if (fn == "main") continue
					if (cnt <= 1) {
						warnings++
						printf "[GLOBAL <= 1 FICHIER] %s\n  Définie : %s:%d (%s)\n  Présente dans (%d) : %s\n\n",
							fn, file, line, sig, cnt, ref_files[fn]
					}
				}
			}
		}
		if (warnings == 0) {
			print "RAS : aucune anomalie détectée."
		}
	}
' "$tmp_refs" "$tmp_defs"
