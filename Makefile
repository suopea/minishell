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

clean:
	rm -fr obj

fclean: clean
	rm -f $(NAME)
	
re: fclean all

.SECONDARY: $(OBJ)
.PHONY: all clean fclean re
