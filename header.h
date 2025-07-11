/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   header.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 22:23:28 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/11 18:18:03 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEADER_H

# define HEADER_H

# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <termios.h>
# include <unistd.h>
# include <readline/history.h>
# include "readline/readline.h"

# define MAX_ARG 262144
# define WHITESPACES "\t\v\n\r "
# define ERRNOENT ": No such file or directory\n"
# define ERRNODIR ": Not a directory\n"
# define ERRISDIR ": is a directory\n"
# define ERRPERM ": Permission denied\n"
# define ERRCMD ": command not found\n"

//int g_sig;

typedef struct s_ah
{
	int				heredoc;
	char			*argv;
	char			*se;
	char			*ee;
}					t_ah;

typedef struct s_env
{
	char			*name;
	char			*value;
	struct s_env	*next;
}					t_env;

typedef enum e_type
{
	EXEC = 100,
	REDIR,
	PIPE
}					t_type;

typedef struct s_cmd
{
	t_type			type;
	t_env			*env;
}					t_cmd;

typedef struct s_exec
{
	t_type			type;
	t_env			*env;
	char			**argv;
}					t_exec;

typedef struct s_pipe
{
	t_type			type;
	t_env			*env;
	t_cmd			*left;
	t_cmd			*right;
}					t_pipe;

typedef struct s_redir
{
	t_type			type;
	t_env			*env;
	int				fd;
	int				oflag;
	char			*f;
	char			*ef;
	t_cmd			*cmd;
}					t_redir;

//PARSER
t_cmd				*buildpipe(t_env *env, t_cmd *left, t_cmd *right);
t_cmd				*buildredir(t_cmd *cmd, char *s, int oflag, int fd);
t_cmd				*buildexec(t_env *env);
void				revredir(t_cmd **cmd);
t_cmd				*parseexec(t_env *env, char **pb, char *ep);
t_cmd				*parsepipe(t_env *env, char **pb, char *ep);
t_cmd				*parseredir(t_env *env, t_cmd *cmd, char **pb, char *pe);
t_cmd				*getcmd(t_env *env, char **pb, char *ep);
int					gettoken(char **ps, char *pe, char **start, char **end);
char				**append_argv(char **argv, char *arg);
int					peek(char **ps, char *es, char *tokn);
int					envonly(char *s1);

char				**freeall(char **str, int j);
void				run_cmd(t_cmd *ast);
void				run_exec(t_cmd *ast);
char				*hundel_quotes(char ch, char c, char **s);
char				**ft_split(char *s, char c);
char				**ft_splitv2(char *str, char c);
char				*get_path(t_env *env, char *str);
void				run_pipe(t_cmd *ast);
void				run_red(t_cmd *ast);
t_cmd				*buildheredoc(t_cmd *cmd, char **fn, int oflag);
void				hundlesignal(int sig);
char				*normilize(char *p, char *pe);
void				ft_putstr_fd(char *s, int fd);
int					run_builtin_parent(t_cmd *ast);
int					run_built_in(t_cmd *ast, int child);
void				run_cmd_solo(t_cmd *ast);
void				run_right(t_cmd *ast);
void				run_cmd2(t_cmd *ast);
void				pipe_exec(t_cmd *cmd, int *pfd, int fd);
void				hundle_error(char *path, char *e, char *out);
void				expand_red(char **file, t_env *env);
void				swap_fd(int *fd, int *rfd);
int					isbuiltin(t_cmd *ast);

// ENVIREMENT
t_env				*preenv(char *envp[]);
char				*getenvvalue(t_env *env, char *name);
int					updateenv(t_env *env, char *name, char *value);
char				*expendenv(t_env *env, char *argv, int heredoc);
char				**env_to_arr(t_env *env);
void				expand_herdoc(t_env *env, char *str, int fd);
t_env				*newenv(char *name, char *value);
void				addenv(t_env *env, char *name, char *value);
void				listenv(t_env *env);
void				delenv(t_env **env, char *name);

// BUILT-IN
int					pwdcmd(void);
int					cdcmd(t_env *env, char *argv[]);
int					echocmd(char *argv[]);
int					exitcmd(char *argv[], int child);
int					exportcmd(t_env *env, char *argv[]);
int					envcmd(t_env *env);
int					unsetcmd(t_env **env, char *argv[]);

// UTILS
int					ft_strcmp(char *s1, char *s2);
int					ft_atoi(char *str);
void				*ft_memset(void *b, int c, size_t len);
char				*ft_strchr(char *s, int c);
size_t				ft_strlen(char *str);
char				*ft_itoa(int nn);
int					ft_isalnum(int c);
int					ft_isalpha(int c);
int					argvlen(char *argv[]);
void				free_arg(char **str);
char				*ft_strjoin(char *s1, char *s2);
char				*ft_strdupv2(char *p, char *pe);
char				*ft_strdup(char *s1);
void				generate_file(int fd[2], int oflag);
void				fill_herdoc(t_env *env, int *fd, char *path, char *tmp);
void				end_fill(char *path, char *str);
void				walkme(char *path, char **ep, char *end);
void				error_cmd(char *path);
int					validname(char *name);
char				*skip_whitespaces(char *str);
void				skip_whitespace(char **s, char *pe);

//sig
void				hundl_sig(t_env *env);
void				updtae_sig(int status);

// ERROR
void				red_error(int fd, char *str);
char				*file_error(char *path);

// CLEAN-UP

void				clean_cmd(t_cmd *cmd);
void				clean_env(t_env *env);
void				clean_env_node(t_env *node);

#endif
