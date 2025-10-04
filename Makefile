NAME	:= minishell
FLAGS	:= -Wextra -Wall -Werror
CC		:= cc
INCLUDE	:= -I include -I libft

SRC		:= $(wildcard src/*.c)
MAIN	:= src/main/main.c
HEADERS := $(wildcard include/*.h)
OBJ		:= ${SRC:src/%.c=obj/%.o}
LIBFT	:= libft/libft.a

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

# tests

test: src/main/main.c tests/print_tokens.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	./test

debug: src/main/main.c tests/print_tokens.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	gdb -tui debug

syntax: src/syntax_check.c tests/syntax_test.c $(LIBFT)
	$(CC) $^ $(INCLUDE) -g -o $@
	./syntax

token: src/tokenize.c tests/tokenizer_test.c $(LIBFT)
	$(CC) $^ $(INCLUDE) -g -o $@
	./tokenize

link: src/linked_list.c tests/linked_list_test.c tests/print_tokens.c $(LIBFT)
	$(CC) $^ $(INCLUDE) -g -o $@
	./link

linktoken: $(SRC) tests/linktoken_test.c tests/print_tokens.c $(LIBFT)
	$(CC) $^ $(INCLUDE) -g -lreadline -o $@
	./linktoken

class: tests/classify_test.c tests/print_tokens.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	./class

expand: tests/expand_test.c tests/print_tokens.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	./expand

rq: tests/remove_quote_test.c tests/print_tokens.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	gdb -tui rq
	# ./rq

gdoc: tests/heredoc_test.c tests/print_tokens.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	gdb -tui gdoc

doc: tests/heredoc_test.c tests/print_tokens.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	./doc

argv: tests/argv_test.c tests/print_tokens.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	./argv

gargv: tests/argv_test.c tests/print_tokens.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	gdb -tui gargv

clean:
	rm -fr obj
	rm -f syntax tokenize link linktoken class expand test debug 
	rm -f doc gdoc ragv gargv

fclean: clean
	rm -f $(NAME)
	make -C libft fclean
	
re: fclean all

.SECONDARY: $(OBJ)
.PHONY: all clean fclean re
