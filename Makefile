NAME = minishell
CC = cc 
FLAGS =   -I ~/.brew/opt/ncurses/include -I ~/.brew/opt/readline/include #-fsanitize=address -g 
INCLUDES = -L ~/.brew/opt/ncurses/lib -L ~/.brew/opt/readline/lib -l ncurses  -l readline
BUILTIN = echo.c environ.c exit.c cd.c pwd.c
UTILS = libft/ft_putstr_fd.c libft/ft_itoa.c libft/ft_splitv2.c libft/ft_isalnum.c libft/ft_isalpha.c libft/ft_strjoin.c libft/ft_strdupv2.c libft/ft_strlen.c libft/ft_strdup.c libft/ft_strchr.c libft/ft_memset.c libft/ft_atoi.c libft/ft_strcmp.c argvlen.c
SRC = main.c  run_cmd.c normilize.c parent.c red.c herdoc.c clean.c $(UTILS) $(BUILTIN) 
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(FLAGS) $(INCLUDES) $(OBJ) -lreadline   -o $@

%.o: %.c header.h
	$(CC) $(FLAGS) -c $< -o $@
clean:
	rm -rf $(OBJ)
fclean: clean
	rm -rf $(NAME)
re: clean all

.PHONY: clean

