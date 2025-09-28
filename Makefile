NAME	:= minishell
FLAGS	:= -Wextra -Wall -Werror
CC		:= cc
INCLUDE	:= -I include -I libft

SRC		:= $(wildcard src/*.c)
HEADERS := $(wildcard include/*.h)
OBJ		:= ${SRC:src/%.c=obj/%.o}
LIBFT	:= libft/libft.a
MAIN	:= main.c

all: $(NAME)
	./minishell

$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(OBJ) $(INCLUDE) $(LIBFT) -o $(NAME)

$(LIBFT):
	make -C libft
	make -C libft clean

obj/%.o: src/%.c $(HEADERS)
	mkdir -p obj
	$(CC) $(FLAGS) $(INCLUDE) -c $< -o $@



# tests

syntax: $(LIBFT) src/syntax_check.c tests/syntax_test.c 
	$(CC) src/syntax_check.c tests/syntax_test.c $(LIBFT) $(INCLUDE) -g -o syntax
# 	gdb -tui syntax
# 	./syntax

token: $(LIBFT) src/tokenize.c tests/tokenizer_test.c
	$(CC) src/tokenize.c tests/tokenizer_test.c $(LIBFT) $(INCLUDE) -g -o tokenize
	./tokenize

linklist: $(LIBFT) src/linked_list.c tests/linked_list_test.c
	$(CC) src/linked_list.c tests/linked_list_test.c $(LIBFT) $(INCLUDE) -g -o linklist
	./linklist



clean:
	rm -fr obj
	rm -f syntax tokenize

fclean: clean
	rm -f $(NAME)
	
re: fclean all

.SECONDARY: $(OBJ)
.PHONY: all clean fclean re
