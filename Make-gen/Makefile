TARGET_OS      := linux
-include _resource/deps.mk

DEPS_CFLAGS    := -I include/
DEPS_LDFLAGS   :=
DEPS_LDLIBS    :=

SRC_DIR        := src
OBJ_DIR        := o/$(TARGET_OS)
NAME           := Make-gen

SRC         := \
	$(SRC_DIR)/deps.c \
	$(SRC_DIR)/emit.c \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/scan.c

OBJ         := \
	$(OBJ_DIR)/deps.o \
	$(OBJ_DIR)/emit.o \
	$(OBJ_DIR)/main.o \
	$(OBJ_DIR)/scan.o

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
