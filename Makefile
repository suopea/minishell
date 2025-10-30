NAME	:= minishell
FLAGS	:= -Wextra -Wall -Werror
CC		:= cc
INCLUDE	:= -I include -I libft

SRC		:= $(wildcard src/*.c)
MAIN	:= src/main/main.c
HEADERS := $(wildcard include/*.h)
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
