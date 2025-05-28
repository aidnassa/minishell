NAME = minishell
CC = cc 
FLAGS = -Wall -Werror -Wextra  -I ~/.brew/opt/ncurses/include -I ~/.brew/opt/readline/include -fsanitize=address -g
INCLUDES = -L ~/.brew/opt/ncurses/lib -L ~/.brew/opt/readline/lib -l ncurses  -l readline
SRC = main.c ft_split.c run_cmd.c normilize.c
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(FLAGS) $(INCLUDES) -lreadline  $(OBJ) -o $@

%.o: %.c
	$(CC) $(FLAGS) -c $< -o $@
clean:
	rm -rf $(OBJ)
fclean: clean
	rm -rf $(NAME)
re: clean all

.PHONY: clean

