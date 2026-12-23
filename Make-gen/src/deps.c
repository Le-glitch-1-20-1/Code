#define _POSIX_C_SOURCE 200809L
#include "make_gen.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static char *xstrdup(const char *s) {
	return strdup(s ? s : "");
}

static void trim_ws(char *s) {
	size_t n = strlen(s);
	while (n > 0 && isspace((unsigned char)s[n - 1])) s[--n] = '\0';
	size_t i = 0;
	while (s[i] && isspace((unsigned char)s[i])) i++;
	if (i > 0) memmove(s, s + i, strlen(s + i) + 1);
}

static void split_csv(const char *raw, StringList *out) {
	sl_init(out);
	if (!raw || !*raw) return;
	char *copy = xstrdup(raw);
	if (!copy) return;
	char *tok = strtok(copy, ",");
	while (tok) {
		trim_ws(tok);
		if (*tok) sl_push(out, tok);
		tok = strtok(NULL, ",");
	}
	free(copy);
}

static void expand_home(const char *in, char *out, size_t out_sz) {
	if (in[0] == '~' && (in[1] == '/' || in[1] == '\0')) {
		const char *home = getenv("HOME");
		if (home) {
			snprintf(out, out_sz, "%s%s", home, in + 1);
			return;
		}
	}
	snprintf(out, out_sz, "%s", in);
}

static void make_prefix(const char *name, char *out, size_t out_sz) {
	size_t i = 0;
	for (; name[i] && i + 1 < out_sz; ++i) {
		unsigned char c = (unsigned char)name[i];
		out[i] = isalnum(c) ? (char)toupper(c) : '_';
	}
	out[i] = '\0';
}

static int path_is_dir(const char *p) {
	struct stat st;
	return p && *p && stat(p, &st) == 0 && S_ISDIR(st.st_mode);
}

static int file_has_header(const char *filepath, const char *header) {
	FILE *f = fopen(filepath, "r");
	if (!f) return 0;

	char line[2048];
	size_t hlen = strlen(header);
	int found = 0;

	while (fgets(line, sizeof(line), f)) {
		const char *p = line;
		while (*p == ' ' || *p == '\t') p++;
		if (*p != '#') continue;
		p++;
		while (*p == ' ' || *p == '\t') p++;
		if (strncmp(p, "include", 7) != 0) continue;

		const char *inc_args = p + 7;
		char *pos = strstr((char *)inc_args, header);
		if (!pos) continue;

		char after = pos[hlen];
		if (after != '"' && after != '>') continue;
		if (pos > inc_args && (pos[-1] == '"' || pos[-1] == '<' || pos[-1] == '/')) {
			found = 1;
			break;
		}
	}

	fclose(f);
	return found;
}

static int list_has_header(const StringList *files, const char *base_sub,
                           const char *target_dir, const char *header) {
	for (size_t i = 0; i < files->count; ++i) {
		char full[4160];
		int n = snprintf(full, sizeof(full), "%s/%s/%s", target_dir, base_sub, files->items[i]);
		if (n > 0 && (size_t)n < sizeof(full) && file_has_header(full, header)) {
			return 1;
		}
	}
	return 0;
}

static void ensure_deps_mk(const char *target_dir, char *out_path, size_t out_sz) {
	char res_dir[4160];
	snprintf(res_dir, sizeof(res_dir), "%s/_resources", target_dir);
	if (mkdir(res_dir, 0755) != 0 && errno != EEXIST) {
		fprintf(stderr, "Avertissement : impossible de créer %s\n", res_dir);
	}
	snprintf(out_path, out_sz, "%s/deps.mk", res_dir);
}

static int match_make_key(const char *line, const char *key, char *val_out, size_t val_sz) {
	size_t klen = strlen(key);
	if (strncmp(line, key, klen) != 0) return 0;
	const char *p = line + klen;
	while (*p == ' ' || *p == '\t') p++;
	if (strncmp(p, ":=", 2) == 0 || strncmp(p, "?=", 2) == 0) {
		p += 2;
	} else if (*p == '=') {
		p += 1;
	} else {
		return 0;
	}
	if (val_out && val_sz > 0) {
		snprintf(val_out, val_sz, "%s", p);
		trim_ws(val_out);
	}
	return 1;
}

static void load_saved_var(const char *deps_mk, const char *key, char *buf, size_t buf_sz) {
	buf[0] = '\0';
	FILE *f = fopen(deps_mk, "r");
	if (!f) return;
	char line[4096];
	while (fgets(line, sizeof(line), f)) {
		if (match_make_key(line, key, buf, buf_sz)) break;
	}
	fclose(f);
}

static void set_deps_mk_var(const char *deps_mk, const char *key, const char *val) {
	StringList lines;
	sl_init(&lines);
	int updated = 0;

	FILE *f = fopen(deps_mk, "r");
	if (f) {
		char line[4096];
		while (fgets(line, sizeof(line), f)) {
			size_t len = strlen(line);
			while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
				line[--len] = '\0';
			if (match_make_key(line, key, NULL, 0)) {
				char newline[4096];
				snprintf(newline, sizeof(newline), "%s := %s", key, val);
				sl_push(&lines, newline);
				updated = 1;
			} else {
				sl_push(&lines, line);
			}
		}
		fclose(f);
	}

	if (!updated) {
		char newline[4096];
		snprintf(newline, sizeof(newline), "%s := %s", key, val);
		sl_push(&lines, newline);
	}

	f = fopen(deps_mk, "w");
	if (f) {
		for (size_t i = 0; i < lines.count; ++i) {
			fprintf(f, "%s\n", lines.items[i]);
		}
		fclose(f);
	}
	sl_free(&lines);
}

static int score_variant(const char *variant_name, const char *target_os, int has_lib_dir) {
	int score = has_lib_dir ? 50 : 0;
	if (target_os && *target_os && strstr(variant_name, target_os)) score += 100;
	if (target_os && strcmp(target_os, "linux") == 0 && strstr(variant_name, "android")) score -= 80;
	return score;
}

static void pick_dir_for_tool(const ToolDef *tool, const char *target_os, int interactive,
                              char *out_dir, size_t out_sz) {
	out_dir[0] = '\0';
	StringList candidates;
	sl_init(&candidates);

	for (size_t r = 0; r < tool->roots.count; ++r) {
		char root[4096];
		expand_home(tool->roots.items[r], root, sizeof(root));
		if (tool->variants.count == 0) {
			if (path_is_dir(root) && !sl_contains(&candidates, root))
				sl_push(&candidates, root);
			continue;
		}
		for (size_t v = 0; v < tool->variants.count; ++v) {
			char full[4160];
			int n = snprintf(full, sizeof(full), "%s/%s", root, tool->variants.items[v]);
			if (n > 0 && (size_t)n < sizeof(full) && path_is_dir(full) && !sl_contains(&candidates, full))
				sl_push(&candidates, full);
		}
	}

	if (candidates.count == 0) {
		if (interactive) {
			printf("[dep] '%s' introuvable. Chemin manuel (vide = système) : ", tool->name);
			fflush(stdout);
			if (fgets(out_dir, (int)out_sz, stdin)) trim_ws(out_dir);
		}
		sl_free(&candidates);
		return;
	}

	int best_idx = 0;
	int best_score = -999999;
	int tie = 0;

	for (size_t i = 0; i < candidates.count; ++i) {
		char lib_probe[4160] = {0};
		if (tool->lib_sub && *tool->lib_sub)
			snprintf(lib_probe, sizeof(lib_probe), "%s/%s", candidates.items[i], tool->lib_sub);
		int sc = score_variant(candidates.items[i], target_os, path_is_dir(lib_probe));
		if (sc > best_score) {
			best_score = sc;
			best_idx = (int)i;
			tie = 0;
		} else if (sc == best_score) {
			tie = 1;
		}
	}

	if (interactive && (tie || candidates.count > 1)) {
		printf("[dep] Plusieurs variantes pour '%s' :\n", tool->name);
		for (size_t i = 0; i < candidates.count; ++i) {
			printf("  %zu) %s%s\n", i + 1, candidates.items[i],
			       ((int)i == best_idx ? " [recommandé]" : ""));
		}
		printf("Choix (Entrée = %d) : ", best_idx + 1);
		fflush(stdout);
		char buf[64];
		if (fgets(buf, sizeof(buf), stdin)) {
			int choice = atoi(buf);
			if (choice >= 1 && (size_t)choice <= candidates.count)
				best_idx = choice - 1;
		}
	}

	snprintf(out_dir, out_sz, "%s", candidates.items[best_idx]);
	sl_free(&candidates);
}

static void init_tool_defaults(ToolDef *t, const char *name) {
	memset(t, 0, sizeof(*t));
	t->name = xstrdup(name);
	char pref[128];
	make_prefix(name, pref, sizeof(pref));
	t->prefix = xstrdup(pref);
	sl_init(&t->headers);
	sl_init(&t->roots);
	sl_init(&t->variants);
	t->inc_sub = xstrdup("include");
	t->lib_sub = xstrdup("lib");
	t->cc = xstrdup("");
	t->cflags = xstrdup("");
	t->ldflags = xstrdup("");
	t->ldlibs = xstrdup("");
	t->template_name = xstrdup("");
}

static ToolDef *find_or_add_tool(ToolDef **tools, size_t *count, const char *name) {
	for (size_t i = 0; i < *count; ++i) {
		if ((*tools)[i].name && strcmp((*tools)[i].name, name) == 0)
			return &(*tools)[i];
	}
	ToolDef *next = realloc(*tools, (*count + 1) * sizeof(ToolDef));
	if (!next) return NULL;
	*tools = next;
	ToolDef *t = &(*tools)[(*count)++];
	init_tool_defaults(t, name);
	return t;
}

static void replace_str(char **dst, const char *val) {
	free(*dst);
	*dst = xstrdup(val);
}

int load_tools_conf_merge(const char *conf_path, ToolDef **tools_io, size_t *count_io) {
	FILE *f = fopen(conf_path, "r");
	if (!f) return -1;

	ToolDef *cur = NULL;
	char line[8192];

	while (fgets(line, sizeof(line), f)) {
		trim_ws(line);
		if (!*line || line[0] == '#' || line[0] == ';') continue;

		if (line[0] == '[') {
			char *end = strchr(line, ']');
			if (!end) continue;
			*end = '\0';
			char *name = line + 1;
			trim_ws(name);
			if (!*name) continue;
			cur = find_or_add_tool(tools_io, count_io, name);
			continue;
		}

		if (!cur) continue;
		char *eq = strchr(line, '=');
		if (!eq) continue;
		*eq = '\0';
		char *key = line;
		char *val = eq + 1;
		trim_ws(key);
		trim_ws(val);

		if (strcmp(key, "prefix") == 0) {
			replace_str(&cur->prefix, val);
		} else if (strcmp(key, "headers") == 0) {
			sl_free(&cur->headers); split_csv(val, &cur->headers);
		} else if (strcmp(key, "dirs") == 0) {
			sl_free(&cur->roots); split_csv(val, &cur->roots);
		} else if (strcmp(key, "variant") == 0 || strcmp(key, "variants") == 0) {
			sl_free(&cur->variants); split_csv(val, &cur->variants);
		} else if (strcmp(key, "inc") == 0) {
			replace_str(&cur->inc_sub, val);
		} else if (strcmp(key, "lib") == 0) {
			replace_str(&cur->lib_sub, val);
		} else if (strcmp(key, "cc") == 0) {
			replace_str(&cur->cc, val);
		} else if (strcmp(key, "cflags") == 0) {
			replace_str(&cur->cflags, val);
		} else if (strcmp(key, "ldflags") == 0) {
			replace_str(&cur->ldflags, val);
		} else if (strcmp(key, "libs") == 0 || strcmp(key, "ldlibs") == 0) {
			replace_str(&cur->ldlibs, val);
		} else if (strcmp(key, "template") == 0) {
			replace_str(&cur->template_name, val);
		}
	}

	fclose(f);
	return 0;
}

void finalize_tools(ToolDef *tools, size_t count) {
	for (size_t i = 0; i < count; ++i) {
		ToolDef *t = &tools[i];
		char buf[512];
		if ((!t->cflags || !*t->cflags) && t->inc_sub && *t->inc_sub) {
			snprintf(buf, sizeof(buf), "-I$(%s_DIR)/%s", t->prefix, t->inc_sub);
			replace_str(&t->cflags, buf);
		}
		if ((!t->ldflags || !*t->ldflags) && t->lib_sub && *t->lib_sub) {
			snprintf(buf, sizeof(buf), "-L$(%s_LIB_DIR)", t->prefix);
			replace_str(&t->ldflags, buf);
		}
	}
}

void free_tools(ToolDef *tools, size_t count) {
	for (size_t i = 0; i < count; ++i) {
		free(tools[i].name);
		free(tools[i].prefix);
		sl_free(&tools[i].headers);
		sl_free(&tools[i].roots);
		sl_free(&tools[i].variants);
		free(tools[i].inc_sub);
		free(tools[i].lib_sub);
		free(tools[i].cc);
		free(tools[i].cflags);
		free(tools[i].ldflags);
		free(tools[i].ldlibs);
		free(tools[i].template_name);
	}
	free(tools);
}

void free_deps(DepConfig *deps, size_t count) {
	for (size_t i = 0; i < count; ++i) {
		free(deps[i].name);
		free(deps[i].prefix);
		free(deps[i].dir);
		free(deps[i].lib_sub);
		free(deps[i].lib_dir);
		free(deps[i].cc);
		free(deps[i].cflags);
		free(deps[i].ldflags);
		free(deps[i].ldlibs);
		free(deps[i].template_name);
	}
	free(deps);
}

int detect_and_resolve_deps(const char *target_dir, const char *target_os, int interactive,
                             const ToolDef *tools, size_t tools_count,
                             const StringList *c_files, const StringList *h_files,
                             DepConfig **deps_out, size_t *deps_count_out) {
	char deps_mk[4160];
	ensure_deps_mk(target_dir, deps_mk, sizeof(deps_mk));

	StringList src_h_files;
	sl_init(&src_h_files);
	char src_dir[4160];
	snprintf(src_dir, sizeof(src_dir), "%s/src", target_dir);
	scan_files_recursive(src_dir, ".h", &src_h_files);

	DepConfig *deps = NULL;
	size_t count = 0;

	for (size_t t = 0; t < tools_count; ++t) {
		const ToolDef *tool = &tools[t];
		int needed = 0;

		for (size_t h = 0; h < tool->headers.count && !needed; ++h) {
			const char *hdr = tool->headers.items[h];
			if (list_has_header(c_files, "src", target_dir, hdr) ||
			    list_has_header(h_files, "include", target_dir, hdr) ||
			    list_has_header(&src_h_files, "src", target_dir, hdr)) {
				needed = 1;
			}
		}
		if (!needed) continue;

		printf("[dep] détecté : %s\n", tool->name);

		char var_dir[128];
		snprintf(var_dir, sizeof(var_dir), "%s_DIR", tool->prefix);

		char chosen_dir[4096] = {0};
		load_saved_var(deps_mk, var_dir, chosen_dir, sizeof(chosen_dir));
		if (!chosen_dir[0]) {
			pick_dir_for_tool(tool, target_os, interactive, chosen_dir, sizeof(chosen_dir));
			if (chosen_dir[0]) set_deps_mk_var(deps_mk, var_dir, chosen_dir);
		}

		char lib_dir[4096] = {0};
		if (chosen_dir[0] && tool->lib_sub && *tool->lib_sub) {
			snprintf(lib_dir, sizeof(lib_dir), "$(%s_DIR)/%s", tool->prefix, tool->lib_sub);
		}

		DepConfig *next = realloc(deps, (count + 1) * sizeof(DepConfig));
		if (!next) {
			free_deps(deps, count);
			sl_free(&src_h_files);
			return -1;
		}
		deps = next;

		deps[count].name = xstrdup(tool->name);
		deps[count].prefix = xstrdup(tool->prefix);
		deps[count].dir = xstrdup(chosen_dir);
		deps[count].lib_sub = xstrdup(tool->lib_sub);
		deps[count].lib_dir = xstrdup(lib_dir);
		deps[count].cc = xstrdup(tool->cc);
		deps[count].cflags = xstrdup(chosen_dir[0] ? tool->cflags : "");
		deps[count].ldflags = xstrdup(lib_dir[0] ? tool->ldflags : "");
		deps[count].ldlibs = xstrdup(tool->ldlibs);
		deps[count].template_name = xstrdup(tool->template_name);
		count++;
	}

	sl_free(&src_h_files);
	*deps_out = deps;
	*deps_count_out = count;
	return 0;
}
