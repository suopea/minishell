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

#  ---------------------------------------------  UNIT TESTS

d: $(MAIN) $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@

debug: $(MAIN) $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	gdb -tui debug

syntax: tests/syntax_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -g -o $@
	./syntax

token: tests/tokenizer_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -g -lreadline -o $@
	./token

link: tests/linked_list_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -g -lreadline -o $@
	./link

linktoken: tests/linktoken_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -g -lreadline -o $@
	./linktoken

class: tests/classify_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	./class

expand: tests/expand_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	./expand

# remove quotes

rq: tests/remove_quote_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	# gdb -tui rq
	./rq

# heredoc

gdoc: tests/heredoc_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	gdb -tui gdoc

doc: tests/heredoc_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	./doc

# combine commands and words into argv

argv: tests/argv_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	./argv

gargv: tests/argv_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	gdb -tui gargv

# find command at index

cindex: tests/cmd_index_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	./cindex

gcindex: tests/cmd_index_test.c $(SRC) $(LIBFT)
	$(CC) $^ $(INCLUDE) -lreadline -g -o $@
	gdb -tui gcindex

clean:
	rm -fr obj
	rm -f syntax token link linktoken class expand rq
	rm -f test debug cindex gcindex d
	rm -f doc gdoc ragv gargv

fclean: clean
	rm -f $(NAME)
	make -C libft fclean
	
re: fclean all

.SECONDARY: $(OBJ)
.PHONY: all clean fclean re
