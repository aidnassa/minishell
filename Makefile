NAME = minishell
CC = cc 
FLAGS =  -Wall -Werror -Wextra -I ~/.brew/opt/ncurses/include -I ~/.brew/opt/readline/include -fsanitize=address -g 
INCLUDES = -L ~/.brew/opt/ncurses/lib -L ~/.brew/opt/readline/lib -l ncurses  -l readline
BUILTIN = built_in/echo.c  built_in/exit.c built_in/cd.c built_in/pwd.c built_in/export.c built_in/exit_utils.c  built_in/unset.c built_in/env.c
ENVIRON = environ/environ.c environ/expender.c environ/init.c environ/init_utils.c
EXEC = execution/error_cmd.c execution/file_error.c  execution/herdoc.c execution/pipe.c execution/run_cmd.c execution/red.c execution/parent.c execution/exec_utils.c
PARSER = parser/buildcmd.c parser/gettoken_utils.c parser/gettoken.c parser/parseexec.c parser/parsepipe.c parser/parseredir.c parser/revredir.c parser/utils.c
UTILS = libft/ft_putstr_fd.c libft/ft_itoa.c libft/ft_splitv2.c libft/ft_isalnum.c libft/ft_isalpha.c libft/ft_strjoin.c libft/ft_strdupv2.c libft/ft_strlen.c libft/ft_strdup.c libft/ft_strchr.c libft/ft_memset.c libft/ft_atoi.c libft/ft_strcmp.c argvlen.c
SRC = main.c   normilize.c clean.c signal.c  $(UTILS) $(BUILTIN) $(EXEC) $(ENVIRON) $(PARSER)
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

