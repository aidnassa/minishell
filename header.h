#ifndef HEADER_H

#define HEADER_H


#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "readline/readline.h"
#include <readline/history.h>
#include <sys/stat.h>
#include <errno.h>

#define whitespaces "\t\v\n\r "

typedef enum e_type
{
	EXEC = 100,
	PIPE,
	REDIR
} t_type;

typedef struct s_cmd
{
	t_type	type;
}	t_cmd;

typedef	struct	s_exec
{
	t_type	type;
	char 	*argv[64];
}	t_exec;

typedef struct	s_pipe
{
	t_type	type;
	t_cmd	*left;
	t_cmd	*right;
}	t_pipe;

typedef struct s_redir
{
	t_type	type;
	int		fd;
	int		oflag;
	char	*f;
	char	*ef;
	t_cmd	*cmd;
} t_redir;

t_cmd	*buildredir(t_cmd *cmd, char *s, char *e, int oflag, int fd);
char	**freeall(char **str, int j);
void 	run_cmd(t_cmd *ast);
void 	run_exec(t_cmd *ast);
char	*hundel_quotes(char ch, char c, char **s);
char	**ft_split(char *s, char c);
char    *get_path(char *str);
void 	run_pipe(t_cmd *ast);
void 	run_red(t_cmd *ast);
t_cmd *buildheredoc(t_cmd *cmd,  char *s, char *e, int oflag);
int str_cmp(char *s1, char *s2);
void hundlesignal(int sig);
char	*normilize(char *s, char *ep);

#endif 
