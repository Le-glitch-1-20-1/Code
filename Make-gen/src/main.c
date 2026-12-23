#include "make_gen.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *basename_of(const char *path) {
	const char *slash = strrchr(path, '/');
	return slash ? slash + 1 : path;
}

static void dir_of(const char *path, char *out, size_t out_sz) {
	const char *slash = strrchr(path, '/');
	if (!slash) {
		snprintf(out, out_sz, ".");
		return;
	}
	size_t len = (size_t)(slash - path);
	if (len == 0) {
		snprintf(out, out_sz, "/");
		return;
	}
	if (len >= out_sz) len = out_sz - 1;
	memcpy(out, path, len);
	out[len] = '\0';
}

static const char *detect_host_os(void) {
#ifdef _WIN32
	return "windows";
#elif defined(__APPLE__)
	return "macos";
#elif defined(__ANDROID__)
	return "android";
#else
	return "linux";
#endif
}

int main(int argc, char **argv) {
	if (argc < 2) {
		fprintf(stderr, "Usage: %s /chemin/vers/projet [nom_binaire] [--target linux|windows|macos|android] [--no-prompt]\n", argv[0]);
		return 1;
	}

	const char *target_dir = argv[1];
	const char *project_name = NULL;
	const char *target_os = "auto";
	int interactive = 1;

	for (int i = 2; i < argc; ++i) {
		if (strcmp(argv[i], "--target") == 0 && i + 1 < argc) {
			target_os = argv[++i];
		} else if (strcmp(argv[i], "--no-prompt") == 0) {
			interactive = 0;
		} else if (!project_name) {
			project_name = argv[i];
		}
	}
	if (!project_name) project_name = basename_of(target_dir);
	if (strcmp(target_os, "auto") == 0) target_os = detect_host_os();

	char base_dir[4096];
	dir_of(argv[0], base_dir, sizeof(base_dir));

	char src_dir[4160], inc_dir[4160];
	snprintf(src_dir, sizeof(src_dir), "%s/src", target_dir);
	snprintf(inc_dir, sizeof(inc_dir), "%s/include", target_dir);

	StringList c_files, h_files;
	sl_init(&c_files);
	sl_init(&h_files);
	scan_files_recursive(src_dir, ".c", &c_files);
	scan_files_recursive(inc_dir, ".h", &h_files);

	ToolDef *tools = NULL;
	size_t tools_count = 0;

	char common_conf[4160], os_conf[4160];
	snprintf(common_conf, sizeof(common_conf), "%s/conf/tools.conf", base_dir);
	snprintf(os_conf, sizeof(os_conf), "%s/conf/tools.%s.conf", base_dir, target_os);

	if (load_tools_conf_merge(common_conf, &tools, &tools_count) != 0) {
		fprintf(stderr, "Erreur : impossible de charger %s\n", common_conf);
		sl_free(&c_files);
		sl_free(&h_files);
		return 1;
	}
	load_tools_conf_merge(os_conf, &tools, &tools_count);
	finalize_tools(tools, tools_count);

	DepConfig *deps = NULL;
	size_t deps_count = 0;
	if (detect_and_resolve_deps(target_dir, target_os, interactive,
	                            tools, tools_count, &c_files, &h_files,
	                            &deps, &deps_count) != 0) {
		fprintf(stderr, "Erreur résolution dépendances\n");
		free_tools(tools, tools_count);
		sl_free(&c_files);
		sl_free(&h_files);
		return 1;
	}

	if (write_makefile(target_dir, base_dir, project_name, target_os, &c_files, deps, deps_count) != 0) {
		free_deps(deps, deps_count);
		free_tools(tools, tools_count);
		sl_free(&c_files);
		sl_free(&h_files);
		return 1;
	}

	printf("Makefile généré (%s) dans : %s/Makefile (%zu .c, %zu .h, %zu deps)\n",
	       target_os, target_dir, c_files.count, h_files.count, deps_count);

	free_deps(deps, deps_count);
	free_tools(tools, tools_count);
	sl_free(&c_files);
	sl_free(&h_files);
	return 0;
}
