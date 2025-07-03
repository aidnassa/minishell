NAME = minishell
CC = cc 
<<<<<<< HEAD
FLAGS = -Wall -Werror -Wextra  -I ~/.brew/opt/ncurses/include -I ~/.brew/opt/readline/include# -fsanitize=address -g
=======
FLAGS = -Wall -Werror -Wextra  -I ~/.brew/opt/ncurses/include -I ~/.brew/opt/readline/include -fsanitize=address -g
>>>>>>> 1f9d1e858ebcf6a40c04b24384b5d845ec07753a
INCLUDES = -L ~/.brew/opt/ncurses/lib -L ~/.brew/opt/readline/lib -l ncurses  -l readline
BUILTIN = echo.c environ.c exit.c cd.c pwd.c
SRC = main.c ft_split.c run_cmd.c normilize.c ft_putstr_fd.c ft_itoa.c ft_splitv2.c parent.c ft_isalnum.c ft_isalpha.c $(BUILTIN) 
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

