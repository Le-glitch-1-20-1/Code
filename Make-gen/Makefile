TARGET_OS      := linux
-include _resource/deps.mk

DEPS_CFLAGS    := -Iinclude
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

CC          ?= gcc
EXT         :=
MKDIR_P     := mkdir -p
RM_RF       := rm -rf

CFLAGS      += -Wall -Wextra -Werror -Wunused -MMD -MP $(DEPS_CFLAGS)
LDFLAGS     += $(DEPS_LDFLAGS) $(DEPS_LDLIBS)

TARGET      := $(NAME)$(EXT)
OBJ         := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC))
EXTRA       :=
EXTRA_OBJ   := $(patsubst %.c,$(OBJ_DIR)/%.o,$(notdir $(EXTRA)))

vpath %.c $(sort $(dir $(SRC)))

all: $(TARGET)

$(TARGET): $(OBJ) $(EXTRA_OBJ)
	@printf "%-55s %-40s %-40s\n" "$(CC) $(CFLAGS) $(LDFLAGS)" "" "-o $(TARGET)"
	@$(CC) $(CFLAGS) $(OBJ) $(EXTRA_OBJ) -o $@ $(LDFLAGS)

define EXTRA_RULE
$(OBJ_DIR)/$(notdir $(1:.c=.o)): $(1) | $(OBJ_DIR)
	@printf "%-55s %-40s %-40s\n" "$(CC) $(CFLAGS)" "-c $(notdir $(1))" "-o $(notdir $(1:.c=.o))"
	@$(CC) $(CFLAGS) -c $(1) -o $$@
endef

$(foreach e,$(EXTRA),$(eval $(call EXTRA_RULE,$(e))))

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	@$(MKDIR_P) $(dir $@)
	@printf "%-55s %-40s %-40s\n" "$(CC) $(CFLAGS)" "-c $(notdir $<)" "-o $(notdir $@)"
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	@$(MKDIR_P) $(OBJ_DIR)

-include $(OBJ:.o=.d) $(EXTRA_OBJ:.o=.d)

clean:
	@$(RM_RF) $(OBJ_DIR)

fclean: clean
	@rm -f $(TARGET)

re: fclean all

.PHONY: all clean fclean re
