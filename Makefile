NAME	:= minishell
FLAGS	:= -Wextra -Wall -Werror
CC		:= cc
INCLUDE	:= -I include -I libft

SRC		:= src/adult_waits.c \
			src/argv.c \
			src/builtin_execution.c\
			src/builtins_echo.c \
			src/builtins_exit.c \
			src/builtins_export.c \
			src/builtins.c \
			src/classify.c \
			src/env_delete.c \
			src/env_helpers.c \
			src/environment.c \
			src/error.c \
			src/execute_lonely.c \
			src/execute_with_friends.c \
			src/execute.c \
			src/exit.c \
			src/expand_2.c \
			src/expand.c \
			src/free.c \
			src/function_shorteners.c \
			src/get_token.c \
			src/helpers.c \
			src/heredoc.c \
			src/linked_list.c \
			src/path.c \
			src/redirect.c \
			src/remove_quote.c \
			src/safer_alternatives.c \
			src/shenanigans.c \
			src/signal_ignore_and_restore.c \
			src/signal.c \
			src/split_token.c \
			src/strings.c \
			src/syntax_1.c \
			src/syntax_2.c \
			src/syntax_check.c \
			src/tokenize.c 
		
MAIN	:= src/main/main.c
HEADERS := include/error_messages.h \
			include/minishell.h
OBJ		:= ${SRC:src/%.c=obj/%.o}
LIBFT	:= libft/libft.a
TEST	:= argv

all: $(NAME)
	./minishell

$(NAME): $(OBJ) $(MAIN) $(LIBFT)
	$(CC) $(OBJ) $(MAIN) $(INCLUDE) -lreadline $(LIBFT) -o $(NAME)

$(LIBFT):
	make -C libft
	make -C libft clean

obj/%.o: src/%.c $(MAIN) $(HEADERS)
	mkdir -p obj
	$(CC) $(FLAGS) $(INCLUDE) -c $< -o $@

#  -------------------------------------------------- TESTING

d: $(MAIN) $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o debug

debug: $(MAIN) $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o debug
	gdb -tui debug

syntax: tests/syntax_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -g -o $@
	./syntax

test: tests/$(TEST)_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -g -lreadline -o unit_test
	./unit_test

gtest: tests/$(TEST)_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -g -lreadline -o unit_test
	gdb -tui unit_test

#  -------------------------------------------------- CLEAN

clean:
	rm -fr obj
	rm -f unit_test

fclean: clean
	rm -f $(NAME)
	make -C libft fclean
	
re: fclean all

.SECONDARY: $(OBJ)
.PHONY: all clean fclean re
