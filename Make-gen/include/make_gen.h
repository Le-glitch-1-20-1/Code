#ifndef MAKEGEN_H
#define MAKEGEN_H

#include <stddef.h>

typedef struct {
	char **items;
	size_t count;
	size_t cap;
} StringList;

typedef struct {
	char *name;
	char *prefix;
	StringList headers;
	StringList roots;
	StringList variants;
	char *inc_sub;
	char *lib_sub;
	char *cc;
	char *cflags;
	char *ldflags;
	char *ldlibs;
	char *template_name;
} ToolDef;

typedef struct {
	char *name;
	char *prefix;
	char *dir;
	char *lib_sub;
	char *lib_dir;
	char *cc;
	char *cflags;
	char *ldflags;
	char *ldlibs;
	char *template_name;
} DepConfig;

void sl_init(StringList *list);
void sl_free(StringList *list);
int  sl_push(StringList *list, const char *s);
int  sl_contains(const StringList *list, const char *s);
void sl_sort(StringList *list);

int  scan_files_recursive(const char *base_dir, const char *ext, StringList *out);

int  load_tools_conf_merge(const char *conf_path, ToolDef **tools_io, size_t *count_io);
void finalize_tools(ToolDef *tools, size_t count);
void free_tools(ToolDef *tools, size_t count);

int  detect_and_resolve_deps(const char *target_dir,
                             const char *target_os,
                             int interactive,
                             const ToolDef *tools,
                             size_t tools_count,
                             const StringList *c_files,
                             const StringList *h_files,
                             DepConfig **deps_out,
                             size_t *deps_count_out);
void free_deps(DepConfig *deps, size_t count);

int  write_makefile(const char *target_dir,
                    const char *base_dir,
                    const char *project_name,
                    const char *target_os,
                    const StringList *c_files,
                    const DepConfig *deps,
                    size_t deps_count);

#endif
