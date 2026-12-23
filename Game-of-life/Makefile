TARGET_OS      := linux
-include _resource/deps.mk

RAYLIB_DIR     ?= /home/le-glitch/Documents/raylib/raylib-linux
RAYLIB_LIB_DIR ?= $(RAYLIB_DIR)/build/raylib

CC             ?= gcc
DEPS_CFLAGS    := -I include/ -I$(RAYLIB_DIR)/src
DEPS_LDFLAGS   := -L$(RAYLIB_LIB_DIR)
DEPS_LDLIBS    := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRC_DIR        := src
OBJ_DIR        := o/$(TARGET_OS)
NAME           := Game-of-life

SRC         := \
	$(SRC_DIR)/app_draw-1.c \
	$(SRC_DIR)/app_draw-2.c \
	$(SRC_DIR)/app_draw-3.c \
	$(SRC_DIR)/app_draw-4.c \
	$(SRC_DIR)/app_init.c \
	$(SRC_DIR)/app_input-1.c \
	$(SRC_DIR)/app_input-2.c \
	$(SRC_DIR)/app_input-3.c \
	$(SRC_DIR)/app_input-4.c \
	$(SRC_DIR)/app_input-5.c \
	$(SRC_DIR)/app_input-6.c \
	$(SRC_DIR)/app_input-7.c \
	$(SRC_DIR)/app_input-8.c \
	$(SRC_DIR)/app_input-9.c \
	$(SRC_DIR)/app_map-1.c \
	$(SRC_DIR)/app_map-2.c \
	$(SRC_DIR)/app_map-3.c \
	$(SRC_DIR)/app_screens-1.c \
	$(SRC_DIR)/app_screens-2.c \
	$(SRC_DIR)/app_screens-3.c \
	$(SRC_DIR)/app_screens-4.c \
	$(SRC_DIR)/app_screens-5.c \
	$(SRC_DIR)/app_screens-6.c \
	$(SRC_DIR)/app_screens-7.c \
	$(SRC_DIR)/app_screens-8.c \
	$(SRC_DIR)/app_undo.c \
	$(SRC_DIR)/chunk.c \
	$(SRC_DIR)/chunk_map-1.c \
	$(SRC_DIR)/chunk_map-2.c \
	$(SRC_DIR)/chunk_map-3.c \
	$(SRC_DIR)/chunk_map-4.c \
	$(SRC_DIR)/config.c \
	$(SRC_DIR)/config_io.c \
	$(SRC_DIR)/config_parse.c \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/renderer_chunk.c \
	$(SRC_DIR)/renderer_coords.c \
	$(SRC_DIR)/renderer_draw.c \
	$(SRC_DIR)/renderer_grid.c \
	$(SRC_DIR)/renderer_theme-1.c \
	$(SRC_DIR)/renderer_theme-2.c \
	$(SRC_DIR)/save-1.c \
	$(SRC_DIR)/save-2.c \
	$(SRC_DIR)/save-3.c \
	$(SRC_DIR)/save-4.c \
	$(SRC_DIR)/save-5.c \
	$(SRC_DIR)/simulation-1.c \
	$(SRC_DIR)/simulation-2.c \
	$(SRC_DIR)/simulation-3.c \
	$(SRC_DIR)/ui-1.c \
	$(SRC_DIR)/ui-2.c \
	$(SRC_DIR)/ui_browser-1.c \
	$(SRC_DIR)/ui_browser-2.c \
	$(SRC_DIR)/ui_browser-3.c \
	$(SRC_DIR)/ui_browser-4.c \
	$(SRC_DIR)/ui_browser-5.c \
	$(SRC_DIR)/ui_browser-6.c \
	$(SRC_DIR)/ui_browser-7.c \
	$(SRC_DIR)/ui_browser-8.c \
	$(SRC_DIR)/ui_browser-9.c \
	$(SRC_DIR)/ui_colors-1.c \
	$(SRC_DIR)/ui_colors-2.c \
	$(SRC_DIR)/ui_colors-3.c \
	$(SRC_DIR)/ui_hud-1.c \
	$(SRC_DIR)/ui_hud-2.c \
	$(SRC_DIR)/ui_icons-1.c \
	$(SRC_DIR)/ui_icons-2.c \
	$(SRC_DIR)/ui_icons-3.c \
	$(SRC_DIR)/ui_icons-4.c \
	$(SRC_DIR)/ui_icons-5.c \
	$(SRC_DIR)/ui_keybinds-1.c \
	$(SRC_DIR)/ui_keybinds-2.c \
	$(SRC_DIR)/ui_keybinds-3.c \
	$(SRC_DIR)/ui_keybinds-4.c \
	$(SRC_DIR)/ui_menu-1.c \
	$(SRC_DIR)/ui_menu-2.c \
	$(SRC_DIR)/ui_random-1.c \
	$(SRC_DIR)/ui_random-2.c \
	$(SRC_DIR)/ui_savezone-1.c \
	$(SRC_DIR)/ui_savezone-2.c \
	$(SRC_DIR)/ui_savezone-3.c \
	$(SRC_DIR)/ui_savezone-4.c \
	$(SRC_DIR)/ui_savezone-5.c \
	$(SRC_DIR)/ui_toolbar-1.c \
	$(SRC_DIR)/ui_toolbar-2.c \
	$(SRC_DIR)/ui_toolbar-3.c \
	$(SRC_DIR)/ui_toolbar-4.c

OBJ         := \
	$(OBJ_DIR)/app_draw-1.o \
	$(OBJ_DIR)/app_draw-2.o \
	$(OBJ_DIR)/app_draw-3.o \
	$(OBJ_DIR)/app_draw-4.o \
	$(OBJ_DIR)/app_init.o \
	$(OBJ_DIR)/app_input-1.o \
	$(OBJ_DIR)/app_input-2.o \
	$(OBJ_DIR)/app_input-3.o \
	$(OBJ_DIR)/app_input-4.o \
	$(OBJ_DIR)/app_input-5.o \
	$(OBJ_DIR)/app_input-6.o \
	$(OBJ_DIR)/app_input-7.o \
	$(OBJ_DIR)/app_input-8.o \
	$(OBJ_DIR)/app_input-9.o \
	$(OBJ_DIR)/app_map-1.o \
	$(OBJ_DIR)/app_map-2.o \
	$(OBJ_DIR)/app_map-3.o \
	$(OBJ_DIR)/app_screens-1.o \
	$(OBJ_DIR)/app_screens-2.o \
	$(OBJ_DIR)/app_screens-3.o \
	$(OBJ_DIR)/app_screens-4.o \
	$(OBJ_DIR)/app_screens-5.o \
	$(OBJ_DIR)/app_screens-6.o \
	$(OBJ_DIR)/app_screens-7.o \
	$(OBJ_DIR)/app_screens-8.o \
	$(OBJ_DIR)/app_undo.o \
	$(OBJ_DIR)/chunk.o \
	$(OBJ_DIR)/chunk_map-1.o \
	$(OBJ_DIR)/chunk_map-2.o \
	$(OBJ_DIR)/chunk_map-3.o \
	$(OBJ_DIR)/chunk_map-4.o \
	$(OBJ_DIR)/config.o \
	$(OBJ_DIR)/config_io.o \
	$(OBJ_DIR)/config_parse.o \
	$(OBJ_DIR)/main.o \
	$(OBJ_DIR)/renderer_chunk.o \
	$(OBJ_DIR)/renderer_coords.o \
	$(OBJ_DIR)/renderer_draw.o \
	$(OBJ_DIR)/renderer_grid.o \
	$(OBJ_DIR)/renderer_theme-1.o \
	$(OBJ_DIR)/renderer_theme-2.o \
	$(OBJ_DIR)/save-1.o \
	$(OBJ_DIR)/save-2.o \
	$(OBJ_DIR)/save-3.o \
	$(OBJ_DIR)/save-4.o \
	$(OBJ_DIR)/save-5.o \
	$(OBJ_DIR)/simulation-1.o \
	$(OBJ_DIR)/simulation-2.o \
	$(OBJ_DIR)/simulation-3.o \
	$(OBJ_DIR)/ui-1.o \
	$(OBJ_DIR)/ui-2.o \
	$(OBJ_DIR)/ui_browser-1.o \
	$(OBJ_DIR)/ui_browser-2.o \
	$(OBJ_DIR)/ui_browser-3.o \
	$(OBJ_DIR)/ui_browser-4.o \
	$(OBJ_DIR)/ui_browser-5.o \
	$(OBJ_DIR)/ui_browser-6.o \
	$(OBJ_DIR)/ui_browser-7.o \
	$(OBJ_DIR)/ui_browser-8.o \
	$(OBJ_DIR)/ui_browser-9.o \
	$(OBJ_DIR)/ui_colors-1.o \
	$(OBJ_DIR)/ui_colors-2.o \
	$(OBJ_DIR)/ui_colors-3.o \
	$(OBJ_DIR)/ui_hud-1.o \
	$(OBJ_DIR)/ui_hud-2.o \
	$(OBJ_DIR)/ui_icons-1.o \
	$(OBJ_DIR)/ui_icons-2.o \
	$(OBJ_DIR)/ui_icons-3.o \
	$(OBJ_DIR)/ui_icons-4.o \
	$(OBJ_DIR)/ui_icons-5.o \
	$(OBJ_DIR)/ui_keybinds-1.o \
	$(OBJ_DIR)/ui_keybinds-2.o \
	$(OBJ_DIR)/ui_keybinds-3.o \
	$(OBJ_DIR)/ui_keybinds-4.o \
	$(OBJ_DIR)/ui_menu-1.o \
	$(OBJ_DIR)/ui_menu-2.o \
	$(OBJ_DIR)/ui_random-1.o \
	$(OBJ_DIR)/ui_random-2.o \
	$(OBJ_DIR)/ui_savezone-1.o \
	$(OBJ_DIR)/ui_savezone-2.o \
	$(OBJ_DIR)/ui_savezone-3.o \
	$(OBJ_DIR)/ui_savezone-4.o \
	$(OBJ_DIR)/ui_savezone-5.o \
	$(OBJ_DIR)/ui_toolbar-1.o \
	$(OBJ_DIR)/ui_toolbar-2.o \
	$(OBJ_DIR)/ui_toolbar-3.o \
	$(OBJ_DIR)/ui_toolbar-4.o

CC         ?= gcc
EXT        :=
MKDIR_P    := mkdir -p
RM_RF      := rm -rf

CFLAGS     += -Wall -Wextra -Werror -Wunused -MMD -MP $(DEPS_CFLAGS)
LDFLAGS    += $(DEPS_LDFLAGS)
LDLIBS     += $(DEPS_LDLIBS)

TARGET     := $(NAME)$(EXT)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@ $(LDFLAGS) $(LDLIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@$(MKDIR_P) $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

-include $(OBJ:.o=.d)

clean:
	$(RM_RF) $(OBJ_DIR)

fclean: clean
	rm -f $(TARGET)

re: fclean all

.PHONY: all clean fclean re
