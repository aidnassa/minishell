NAME = minishell
CC = cc 
FLAGS = -Wall -Werror -Wextra  -I ~/.brew/opt/ncurses/include -I ~/.brew/opt/readline/include# -fsanitize=address -g -O1
INCLUDES = -L ~/.brew/opt/ncurses/lib -L ~/.brew/opt/readline/lib -l ncurses  -l readline
BUILTIN = echo.c environ.c exit.c cd.c pwd.c
UTILS = ft_putstr_fd.c ft_itoa.c ft_splitv2.c ft_isalnum.c ft_isalpha.c argvlen.c ft_strjoin.c 
SRC = main.c ft_split.c run_cmd.c normilize.c parent.c red.c $(UTILS) $(BUILTIN) 
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(FLAGS) $(INCLUDES) -lreadline  $(OBJ) -o $@

%.o: %.c header.h
	$(CC) $(FLAGS) -c $< -o $@
clean:
	rm -rf $(OBJ)
fclean: clean
	rm -rf $(NAME)
re: clean all

.PHONY: clean

