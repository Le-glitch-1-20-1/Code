TARGET_OS      := linux
-include _resource/deps.mk

DEPS_CFLAGS    := -I include/
DEPS_LDFLAGS   :=
DEPS_LDLIBS    :=

SRC_DIR        := src
OBJ_DIR        := o/$(TARGET_OS)
NAME           := Ascii-art

SRC         := \
	$(SRC_DIR)/display_utils.c \
	$(SRC_DIR)/main.c

OBJ         := \
	$(OBJ_DIR)/display_utils.o \
	$(OBJ_DIR)/main.o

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
