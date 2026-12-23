# ---------------------------------- COLORS ---------------------------------- #
DEF     = \033[0m
BOLD    = \033[1m
CUR     = \033[3m
UL      = \033[4m
UP      = \033[A

RED     = \033[38;5;124m
LBLUE   = \033[38;5;153m
LYELLOW = \033[38;5;228m
LPURPLE = \033[38;5;189m
LGREEN  = \033[38;5;155m

# --------------------------------- COMPILER --------------------------------- #
CC = cc -Wall -Wextra -Werror #-g3 -fsanitize=address
CFLAGS += -I/opt/homebrew/opt/readline/include -Wall -Wextra -Werror
LDFLAGS += -L/opt/homebrew/opt/readline/lib -lreadline

# --------------------------------- LIBFT SETTINGS ------------------------ #
LIBFT_DIR = lib
LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_INC = -I$(LIBFT_DIR)
LIBFT_FLAGS = -L$(LIBFT_DIR) -lft

# --------------------------------- PROJECT SETTINGS ------------------------ #
NAME = minishell
SRC_DIR = src/

# Sous-dossiers
PARSE_DIR = ${SRC_DIR}parse/
UTILS_DIR = ${SRC_DIR}utils/
BUILTIN_DIR = ${SRC_DIR}builtin/
EXEC_DIR = ${SRC_DIR}exec/
HANDLE_DIR = ${SRC_DIR}handle/

# Fichiers sources dans chaque dossier
SRC_PARSE = $(addprefix $(PARSE_DIR), parsing.c parsing_quotes.c utils_parsing.c)
SRC_UTILS = $(addprefix $(UTILS_DIR), utils.c utils_2.c utils_3.c utils_4.c utils_5.c utils_6.c utils_7.c utils_8.c utils_9.c utils_10.c utils_11.c utils_12.c env_utils.c env_utils_2.c export_utils.c export_utils_2.c cd_utils.c)
SRC_BUILTIN = $(addprefix $(BUILTIN_DIR), env.c pwd.c unset.c cd.c echo.c export.c exit.c builtins.c)
SRC_EXEC = $(addprefix $(EXEC_DIR), exec.c exec_builtins.c exec_utils_2.c exec_single.c exec_single_2.c exec_pipe.c exec_pipe_2.c exec_child.c exec_child_2.c)
SRC_HANDLE = $(addprefix $(HANDLE_DIR), error.c free.c redirections.c signals.c signals_2.c heredoc.c)

# Fichier principal
SRC_MAIN = $(SRC_DIR)minishell.c

# Combinaison de toutes les sources
SRC = $(SRC_MAIN) $(SRC_PARSE) $(SRC_UTILS) $(SRC_BUILTIN) $(SRC_EXEC) $(SRC_HANDLE)
OBJ = $(SRC:.c=.o)
TOTAL_OBJ = $(words $(OBJ))
COMPILED_OBJ = 0

# --------------------------------- RULES --------------------------------- #
all: $(LIBFT) $(NAME)

# Compilation de la libft
$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR)

# Compilation de Minishell avec libft
$(NAME): $(OBJ)
	@$(CC) $(CFLAGS) $(LIBFT_INC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LIBFT_FLAGS)
	@printf "\r${LYELLOW}Compiling: ${LGREEN}COMPILED ✅ ${LYELLOW}Progress: [%-50s] (%d/%d)${DEF}\n" \
		$$(printf '#%.0s' $$(seq 1 50)) $(TOTAL_OBJ) $(TOTAL_OBJ)
	@echo "\n${BOLD}${LGREEN}✔ Compilation completed successfully!${DEF}\n"

# --------------------------------- OBJECTS COMPILATION (barre de progression + nom fichier) -------------------- #
%.o: %.c
	@$(eval COMPILED_OBJ=$(shell echo $$(($(COMPILED_OBJ) + 1))))
	@$(CC) $(CFLAGS) $(LIBFT_INC) -c $< -o $@
	@printf "\r${LYELLOW}Compiling: ${LPURPLE}%-30s ${LYELLOW}Progress: [%-50s] (%d/%d)\r${DEF}" \
		$< \
		$$(printf '#%.0s' $$(seq 1 $$(($(COMPILED_OBJ)*50/$(TOTAL_OBJ))))) \
		$(COMPILED_OBJ) $(TOTAL_OBJ)

# --------------------------------- CLEANING ------------------------------- #
clean:
	@rm -f $(OBJ) $(TARGET)
	@$(MAKE) -C $(LIBFT_DIR) clean
	@echo "${RED}${BOLD}🗑️  Cleaning object files...${DEF}"

fclean: clean
	@rm -f $(OBJ) $(TARGET)rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean
	@echo "${RED}${BOLD}🗑️  Cleaning binary file and libft...${DEF}"

# --------------------------------- REBUILDING ----------------------------- #
re: fclean all

# --------------------------------- PHONY TARGETS -------------------------- #
.PHONY: all clean fclean re
