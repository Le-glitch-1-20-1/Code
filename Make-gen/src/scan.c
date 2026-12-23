#define _POSIX_C_SOURCE 200809L
#include "make_gen.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

void sl_init(StringList *list) {
	list->items = NULL;
	list->count = 0;
	list->cap = 0;
}

void sl_free(StringList *list) {
	for (size_t i = 0; i < list->count; ++i) {
		free(list->items[i]);
	}
	free(list->items);
	list->items = NULL;
	list->count = 0;
	list->cap = 0;
}

int sl_contains(const StringList *list, const char *s) {
	if (!s) return 0;
	for (size_t i = 0; i < list->count; ++i) {
		if (strcmp(list->items[i], s) == 0) return 1;
	}
	return 0;
}

int sl_push(StringList *list, const char *s) {
	if (!s) return -1;
	if (list->count == list->cap) {
		size_t next_cap = list->cap == 0 ? 16 : list->cap * 2;
		char **next = realloc(list->items, next_cap * sizeof(char *));
		if (!next) return -1;
		list->items = next;
		list->cap = next_cap;
	}
	char *copy = strdup(s);
	if (!copy) return -1;
	list->items[list->count++] = copy;
	return 0;
}

static int cmp_str(const void *a, const void *b) {
	const char *sa = *(const char * const *)a;
	const char *sb = *(const char * const *)b;
	return strcmp(sa, sb);
}

void sl_sort(StringList *list) {
	if (list->count > 1) {
		qsort(list->items, list->count, sizeof(char *), cmp_str);
	}
}

static int has_suffix(const char *name, const char *ext) {
	size_t nlen = strlen(name);
	size_t elen = strlen(ext);
	return nlen >= elen && strcmp(name + nlen - elen, ext) == 0;
}

static int walk_dir(const char *root, const char *rel, const char *ext, StringList *out) {
	char path[4096];
	int n;
	if (rel[0] == '\0') {
		n = snprintf(path, sizeof(path), "%s", root);
	} else {
		n = snprintf(path, sizeof(path), "%s/%s", root, rel);
	}
	if (n < 0 || (size_t)n >= sizeof(path)) return 0;

	DIR *dir = opendir(path);
	if (!dir) return 0;

	struct dirent *ent;
	while ((ent = readdir(dir)) != NULL) {
		if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) {
			continue;
		}

		char next_rel[4096];
		char next_full[4096];
		if (rel[0] == '\0') {
			n = snprintf(next_rel, sizeof(next_rel), "%s", ent->d_name);
		} else {
			n = snprintf(next_rel, sizeof(next_rel), "%s/%s", rel, ent->d_name);
		}
		if (n < 0 || (size_t)n >= sizeof(next_rel)) continue;

		n = snprintf(next_full, sizeof(next_full), "%s/%s", root, next_rel);
		if (n < 0 || (size_t)n >= sizeof(next_full)) continue;

		struct stat st;
		if (stat(next_full, &st) != 0) continue;

		if (S_ISDIR(st.st_mode)) {
			walk_dir(root, next_rel, ext, out);
		} else if (S_ISREG(st.st_mode) && has_suffix(ent->d_name, ext)) {
			sl_push(out, next_rel);
		}
	}

	closedir(dir);
	return 0;
}

int scan_files_recursive(const char *base_dir, const char *ext, StringList *out) {
	int rc = walk_dir(base_dir, "", ext, out);
	sl_sort(out);
	return rc;
}
