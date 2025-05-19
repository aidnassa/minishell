NAME = minishell
CC = cc
FLAGS = -Wall -Werror -Wextra -fsanitize=address -g

SRC = main.c ft_split.c run_cmd.c normilize.c
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(FLAGS) -lreadline $? -o $@

%.o: %.c
	$(CC) $(FLAGS) -c $< -o $@
clean:
	rm -rf $(OBJ)
fclean: clean
	rm -rf $(NAME)
re: clean all

.PHONY: clean

