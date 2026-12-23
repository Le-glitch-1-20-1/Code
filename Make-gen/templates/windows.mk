CC         ?= x86_64-w64-mingw32-gcc
EXT        := .exe
MKDIR_P    := mkdir -p
RM_RF      := rm -rf

CFLAGS     += -Wall -Wextra -Werror -MMD -MP $(DEPS_CFLAGS)
LDFLAGS    += -static-libgcc $(DEPS_LDFLAGS)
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
