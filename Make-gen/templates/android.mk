CC         ?= aarch64-linux-android33-clang
EXT        := .so
MKDIR_P    := mkdir -p
RM_RF      := rm -rf

CFLAGS     += -fPIC -Wall -Wextra -Werror -MMD -MP $(DEPS_CFLAGS)
LDFLAGS    += -shared $(DEPS_LDFLAGS)
LDLIBS     += $(DEPS_LDLIBS)

TARGET     := lib$(NAME)$(EXT)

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
