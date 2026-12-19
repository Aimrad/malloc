# Verif HOSTTYPE ENV

ifeq ($(origin HOSTTYPE), environment)
	HOSTTYPE := $(HOSTTYPE)_$(shell uname -s)
else ifeq ($(HOSTTYPE),)
	HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif

#Variables

NAME		= libft_malloc_$(HOSTTYPE).so
INCLUDE		= includes
LIBFT		= libft
SRC_DIR		= srcs/
OBJ_DIR		= obj/
CC			= gcc
CFLAGS		= -Wall -Werror -Wextra -fPIC
DEBUGFLAGS	= -g3 -O0
TEST_NAME	= malloc_test
TEST_SRC	= tests/preload_test.c
RM			= rm -f
AR			= ar rcs

# Colors

DEF_COLOR = \033[0;39m
GRAY = \033[0;90m
RED = \033[0;91m
GREEN = \033[0;92m
YELLOW = \033[0;93m
BLUE = \033[0;94m
MAGENTA = \033[0;95m
CYAN = \033[0;96m
WHITE = \033[0;97m

#Sources

SRC_FILES	= ft_malloc ft_malloc_utils ft_malloc_alloc ft_malloc_free ft_malloc_find ft_malloc_realloc ft_malloc_show

SRC 		= 	$(addprefix $(SRC_DIR), $(addsuffix .c, $(SRC_FILES)))
OBJ 		= 	$(addprefix $(OBJ_DIR), $(addsuffix .o, $(SRC_FILES)))

###

OBJF		=	.cache_exists

all:		$(NAME)

debug:		$(LIBFT)/libft.a
			@$(CC) $(DEBUGFLAGS) -I$(INCLUDE) -I$(LIBFT)/include $(SRC) $(TEST_SRC) $(LIBFT)/libft.a -o a.out
			@echo "$(GREEN)debug executable compiled!$(DEF_COLOR)"

test:		$(LIBFT)/libft.a
			@$(CC) $(CFLAGS) $(DEBUGFLAGS) -DMALLOC_TEST -I$(INCLUDE) -I$(LIBFT)/include $(SRC) $(TEST_SRC) $(LIBFT)/libft.a -o $(TEST_NAME)
			@./$(TEST_NAME)

test-debug:	$(LIBFT)/libft.a
			@$(CC) $(CFLAGS) $(DEBUGFLAGS) -DMALLOC_TEST -I$(INCLUDE) -I$(LIBFT)/include $(SRC) $(TEST_SRC) $(LIBFT)/libft.a -o $(TEST_NAME)

test-valgrind:	test-debug
			@valgrind --leak-check=full --error-exitcode=1 ./$(TEST_NAME)

$(LIBFT)/libft.a:
			@$(MAKE) -C $(LIBFT)

$(NAME):	$(OBJ) $(LIBFT)/libft.a
			@$(CC) -shared -o $(NAME) $(OBJ) $(LIBFT)/libft.a
			@ln -sf $(NAME) libft_malloc.so
			@echo "$(GREEN)malloc compiled!$(DEF_COLOR)"

$(OBJ_DIR)%.o: $(SRC_DIR)%.c | $(OBJF)
			@echo "$(YELLOW)Compiling: $< $(DEF_COLOR)"
			@$(CC) $(CFLAGS) -I$(INCLUDE) -c $< -o $@

$(OBJF):
			@mkdir -p $(OBJ_DIR)

clean:
			@$(RM) -rf $(OBJ_DIR)
			@make clean -C $(LIBFT)
			@echo "$(BLUE)malloc object files cleaned!$(DEF_COLOR)"

fclean:		clean
			@$(RM) -f $(NAME)
			@$(RM) -f $(LIBFT)/libft.a
			@$(RM) libft_malloc.so
			@$(RM) a.out
			@$(RM) $(TEST_NAME)
			@echo "$(CYAN)malloc executable files cleaned!$(DEF_COLOR)"
			@echo "$(CYAN)libft executable files cleaned!$(DEF_COLOR)"

re:			fclean all
			@echo "$(GREEN)Cleaned and rebuilt everything for malloc!$(DEF_COLOR)"

norm:
			@norminette $(SRC) $(INCLUDE) $(LIBFT) | grep -v Norme -B1 || true

.PHONY:		all debug test test-debug test-valgrind clean fclean re norm