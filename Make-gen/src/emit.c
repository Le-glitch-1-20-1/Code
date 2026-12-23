#include "make_gen.h"
#include <stdio.h>
#include <string.h>

static void replace_ext_to_o(const char *rel_c, char *out, size_t out_sz) {
	snprintf(out, out_sz, "%s", rel_c);
	char *dot = strrchr(out, '.');
	if (dot && strcmp(dot, ".c") == 0) strcpy(dot, ".o");
}

static int copy_template_into(FILE *out, const char *base_dir, const char *tpl_name) {
	char path[4160];
	snprintf(path, sizeof(path), "%s/templates/%s.mk", base_dir, tpl_name);
	FILE *tf = fopen(path, "r");
	if (!tf) return -1;
	char buf[4096];
	size_t n;
	while ((n = fread(buf, 1, sizeof(buf), tf)) > 0) {
		fwrite(buf, 1, n, out);
	}
	fclose(tf);
	return 0;
}

int write_makefile(const char *target_dir, const char *base_dir,
                   const char *project_name, const char *target_os,
                   const StringList *c_files, const DepConfig *deps, size_t deps_count) {
	char mk_path[4160];
	snprintf(mk_path, sizeof(mk_path), "%s/Makefile", target_dir);
	FILE *f = fopen(mk_path, "w");
	if (!f) { perror("fopen Makefile"); return -1; }

	const char *tpl = target_os;
	const char *cc_override = NULL;
	int tpl_set = 0;
	for (size_t i = 0; i < deps_count; ++i) {
		if (!cc_override && deps[i].cc && *deps[i].cc) cc_override = deps[i].cc;
		if (!tpl_set && deps[i].template_name && *deps[i].template_name) {
			tpl = deps[i].template_name;
			tpl_set = 1;
		}
	}

	fprintf(f, "TARGET_OS      := %s\n", target_os);
	fprintf(f, "-include _resource/deps.mk\n\n");

	for (size_t i = 0; i < deps_count; ++i) {
		if (deps[i].dir && *deps[i].dir)
			fprintf(f, "%s_DIR     ?= %s\n", deps[i].prefix, deps[i].dir);
		if (deps[i].lib_dir && *deps[i].lib_dir)
			fprintf(f, "%s_LIB_DIR ?= %s\n", deps[i].prefix, deps[i].lib_dir);
	}
	if (deps_count > 0) fprintf(f, "\n");

	if (cc_override) fprintf(f, "CC             ?= %s\n", cc_override);
	fprintf(f, "DEPS_CFLAGS    := -I include/");
	for (size_t i = 0; i < deps_count; ++i)
		if (deps[i].cflags && *deps[i].cflags) fprintf(f, " %s", deps[i].cflags);
	fprintf(f, "\n");

	fprintf(f, "DEPS_LDFLAGS   :=");
	for (size_t i = 0; i < deps_count; ++i)
		if (deps[i].ldflags && *deps[i].ldflags) fprintf(f, " %s", deps[i].ldflags);
	fprintf(f, "\n");

	fprintf(f, "DEPS_LDLIBS    :=");
	for (size_t i = 0; i < deps_count; ++i)
		if (deps[i].ldlibs && *deps[i].ldlibs) fprintf(f, " %s", deps[i].ldlibs);
	fprintf(f, "\n\n");

	fprintf(f, "SRC_DIR        := src\nOBJ_DIR        := o/$(TARGET_OS)\nNAME           := %s\n\n", project_name);

	fprintf(f, "SRC         := \\\n");
	for (size_t i = 0; i < c_files->count; ++i)
		fprintf(f, "\t$(SRC_DIR)/%s%s\n", c_files->items[i], (i + 1 < c_files->count) ? " \\" : "");
	fprintf(f, "\nOBJ         := \\\n");
	for (size_t i = 0; i < c_files->count; ++i) {
		char o_rel[4096];
		replace_ext_to_o(c_files->items[i], o_rel, sizeof(o_rel));
		fprintf(f, "\t$(OBJ_DIR)/%s%s\n", o_rel, (i + 1 < c_files->count) ? " \\" : "");
	}
	fprintf(f, "\n");

	if (copy_template_into(f, base_dir, tpl) != 0) {
		if (copy_template_into(f, base_dir, "linux") != 0) {
			fprintf(f, "CC             ?= gcc\n");
			fprintf(f, "CFLAGS         += -Wall -Wextra -Werror -MMD -MP $(DEPS_CFLAGS)\n");
			fprintf(f, "LDFLAGS        += $(DEPS_LDFLAGS)\n");
			fprintf(f, "LDLIBS         += $(DEPS_LDLIBS)\n\n");
			fprintf(f, "all: $(NAME)\n\n$(NAME): $(OBJ)\n\t$(CC) $(CFLAGS) $(OBJ) -o $@ $(LDFLAGS) $(LDLIBS)\n\n");
			fprintf(f, "$(OBJ_DIR)/%%.o: $(SRC_DIR)/%%.c\n\t@mkdir -p $(dir $@)\n\t$(CC) $(CFLAGS) -c $< -o $@\n\n");
			fprintf(f, "-include $(OBJ:.o=.d)\n\n");
			fprintf(f, "clean:\n\trm -rf $(OBJ_DIR)\n\nfclean: clean\n\trm -f $(NAME)\n\nre: fclean all\n\n.PHONY: all clean fclean re\n");
		}
	}

	fclose(f);
	return 0;
}
