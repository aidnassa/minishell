#include "header.h"

extern	int nmb;
char	*str_cat(char *dst, char *src);

void	run_cmd(t_cmd *ast)
{
	if (!ast)
		return ;
	if (ast->type == EXEC)
		run_exec(ast);
	else if (ast->type == REDIR)
		run_red(ast);
	else if (ast->type == PIPE)
		run_pipe(ast);
}
void	run_cmd2(t_cmd *ast)
{
	if (!ast)
		return ;
	if (ast->type == EXEC)
		run_exec(ast);
	else if (ast->type == REDIR)
		run_red(ast);
	else if (ast->type == PIPE)
		run_right(ast);
}

void run_right(t_cmd *ast)
{
	t_pipe *pip;

	if (!ast)
		return ;
	pip = (t_pipe *)ast;
	int		pipefd[2];
	int		status;
	pid_t	pid1;
	pid_t	pid2;

	pip = (t_pipe *)ast;
	pipe(pipefd);
	pid1 = fork();
	if (pid1 == 0)
	{
		signal(SIGQUIT, SIG_DFL);
		signal(SIGINT, SIG_DFL);
		dup2(pipefd[1], 1);
		close(pipefd[0]);
		close(pipefd[1]);
		run_cmd((t_cmd *)pip->left);
	}
    pid2 = fork();
    if (pid2 == 0)
    {
		signal(SIGQUIT, SIG_DFL);
		signal(SIGINT, SIG_DFL);
        dup2(pipefd[0], 0);
        close(pipefd[1]);
        close(pipefd[0]);
        run_cmd2((t_cmd *)pip->right);
    }
	close(pipefd[1]);
    close(pipefd[0]); 
	waitpid(pid1, &status, 0);
	waitpid(pid2, &status, 0);
	if(WIFEXITED(status))
		exit(WEXITSTATUS(status));
	else if(WIFSIGNALED(status))
		exit(WTERMSIG(status));
}

void	run_pipe(t_cmd *ast)
{
	t_pipe	*pip;
	int		pipefd[2];
	int		status;
	pid_t	pid1;
	pid_t	pid2;

	if (!ast)
		return ;
	pip = (t_pipe *)ast;
	pipe(pipefd);
	pid1 = fork();
	if (pid1 == 0)
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		dup2(pipefd[1], 1);
		close(pipefd[0]);
		close(pipefd[1]);
		run_cmd((t_cmd *)pip->left);
	}
    pid2 = fork();
    if (pid2 == 0)
    {
		signal(SIGQUIT, SIG_DFL);
		signal(SIGINT, SIG_DFL);
        dup2(pipefd[0], 0);
        close(pipefd[1]);
        close(pipefd[0]);
        run_cmd2((t_cmd *)pip->right);
    }
    close(pipefd[0]);
    close(pipefd[1]);
	signal(SIGINT, SIG_IGN);
    waitpid(pid1, &status, 0);
    waitpid(pid2, &status, 0);
	if(WIFEXITED(status))
		updateenv(env, "?", ft_itoa(WEXITSTATUS(status)));
	else
		nmb = status;
}



int execute_buitin(t_exec *exec)
{
	int	status;
	
	status = -1;
	if (!strcmp(exec->argv[0], "echo"))
		status = echocmd(exec->argv);
	else if (!strcmp(exec->argv[0], "export"))
		status = exportcmd(exec->argv, env);
	else if (!strcmp(exec->argv[0], "unset"))
		status = unsetcmd(exec->argv, &env);
	else if (!strcmp(exec->argv[0], "env"))
		status = envcmd(env);
	else if (!strcmp(exec->argv[0], "exit"))
		status = exitcmd(exec->argv);
	else if (!strcmp(exec->argv[0], "cd"))
		status = cdcmd(exec->argv);
	else if (!strcmp(exec->argv[0], "pwd"))
		status = pwdcmd();
	return (status);
}

void	walkme(char *path, char **ep, char *end)
{
	int		i;
	char	*p;

	i = 0;
	p = *ep;
	if (path != p && p != end && p[i] == 0)
		p[i++] = '/';
	while (p[i] && p[i] != '/')
		i++;
	if (p[i] == '/')
	{
		while (p[i] == '/' && p[i + 1] == '/')
			i++;
		p[i] = 0;
	}
	*ep = p + i;
}
char	*checkpath(char *path, char *p, char *ep)
{
	struct stat	st;

	if (stat(path, &st) == -1)
		return (ERRNOENT);
	else if (st.st_mode & S_IFDIR && p >= ep)
		return (ERRISDIR);
	else if (st.st_mode & S_IFMT && (st.st_mode & S_IXUSR) == 0 && p >= ep)
		return (ERRPERM);
	else if (st.st_mode & S_IFMT && (st.st_mode & S_IFDIR) == 0 && p < ep)
		return (ERRNODIR);
	return (ERRCMD);
}

void	error_cmd(char *path)
{
	int			n;
	char		*p;
	char		*ep;
	char		*out;

	n = 1;
	if (!strchr(path, '/'))
	{
		n = 0;
		out = ERRCMD;
	}
	p = path;
	ep = path + strlen(path);
	while (*p == '/')
		p++;
	while (n)
	{
		walkme(path, &p, ep);
		out = checkpath(path, p, ep);
		if (out != ERRCMD|| p >= ep)
			break;
	}
	ft_putstr_fd(path, 2);
	ft_putstr_fd(out, 2);
	if (out == ERRCMD || out == ERRNOENT)
		exit(127);
	exit(126);
}

void	run_exec(t_cmd *ast)
{
	int		status;
	char	*path;
	t_exec	*exec;

	exec = (t_exec *)ast;
	if (!exec || !exec->argv)
		exit(0);
	status = execute_buitin(exec);
	if (status != -1)
		exit(status);
	if (strchr(exec->argv[0], '/') || (exec->argv[0][0] == '.'))
		path = strdup(exec->argv[0]);
	else
		path = get_path(exec->argv[0]);
	free(exec->argv[0]);
	exec->argv[0] = path;
	execve(path, exec->argv, env_to_arr(env));
	error_cmd(path);
}
void free_arg(char **str)
{
	while (*str)
	{
		free(*str);
		str++;
	}
	free(str);
}

char	*get_path(char *str)
{
	char		*path;
	char		**paths;
	int			i;
	int			flag;
	char		*rtn;
	struct stat	st;

	i = 0;
	if (str && *str == 0)
		return (strdup(str));
	path = getenvvalue(env, strdup("PATH"));
	paths = ft_split(path, ':');
	while (paths[i])
	{
		rtn = str_cat(paths[i], "/");
		rtn = str_cat(rtn, str);
		flag = stat(rtn, &st);
		if (flag == 0 && (st.st_mode & S_IXUSR))
			return (rtn);
		free(rtn);
		i++;
	}
	free_arg(paths);
	return (strdup(str));
}

char	*str_cat(char *dst, char *src)
{
	char	*rtn;
	int		len;
	int		i;
	int		j;

	if (!dst || !src)
		return (NULL);
	len = strlen(dst) + strlen(src);
	rtn = malloc(len + 1);
	if (!rtn)
		return (NULL);
	i = 0;
	while (dst[i])
	{
		rtn[i] = dst[i];
		i++;
	}
	j = 0;
	while (src[j])
		rtn[i++] = src[j++];
	rtn[i] = '\0';
	return (rtn);
}
char 	*chek_file(char *path, char *p, char *ep)
{
	struct stat st;
	if (stat(path, &st) == -1)
		return (ERRNOENT);
	else if (st.st_mode & S_IFDIR && p >= ep)
		return (ERRISDIR);
	else if (st.st_mode & S_IFMT && (st.st_mode & S_IWUSR  || st.st_mode & S_IRUSR) == 0 && p >= ep)
		return (ERRPERM);
	else if (st.st_mode & S_IFMT && (st.st_mode & S_IFDIR) == 0 && p < ep)
		return (ERRNODIR);
	return(NULL);
}
char  *file_error(char *path)
{
	char		*p;
	char		*ep;
	char		*out;

	p = path;
	ep = p + strlen(path);
	while (*p == '/')
		p++;
	while (1)
	{
		walkme(path , &p, ep);
		out = chek_file(path, p, ep);
		if (out || p == ep)
			break;
	}
	if (out)
	{
		ft_putstr_fd(path, 2);
		ft_putstr_fd(out, 2);
		return(out);
	}
	return(NULL);
}
void	run_red(t_cmd *ast)
{
	t_redir	*red;
	int		fd;
	int		old_fd;

	red = (t_redir *)ast;
	if (red->f == NULL)
	{
		fd = red->fd;
		red->fd = 0;
	}
	else
	{
		fd = open(red->f, red->oflag, 0644);
		if (file_error(red->f))
			exit(1);
	}
	old_fd = dup(red->fd);
	if (fd == -1)
	{
		perror("open");
		exit(1);
	}
	if (dup2(fd, red->fd) == -1)
	{
		close(fd);
		perror("dup2");
		exit(1);
	}
	close(fd);
	run_cmd(red->cmd);
	dup2(old_fd, red->fd);
	close(old_fd);
}


char	*ft_strdup(char *p, char *pe)
{
	size_t	n;
	char	*s;

	n = (pe - p) + 1;
	s = malloc(n);
	if (!s)
		return (NULL);
	strlcpy(s, p, n);
	return (s);
}

#include <termios.h>

t_cmd	*buildheredoc(t_cmd *cmd, char *s, char *e, int oflag)
{
	char	*str;
	char	*path;
	static int cnt = 1;
	char	*str2;
	int		fd;
	int		fd2;
	int status;
	int pid;
	struct termios	tr;

	str2 = ft_strdup(s, e);
	path = str_cat("/tmp/filered", ft_itoa(cnt));
	cnt++;
	fd = open(path, oflag, 0644);
	fd2 = open(path, oflag, 0644);
	unlink(path);
	free(path);
	tcgetattr(0, &tr);
	pid = fork();
	printf("[%s]\n", str2);
	if (pid == 0)
	{
		signal(SIGINT, SIG_DFL);
		while (1)
		{
			str = readline(">");
			if (!str || !str_cmp(str, str2))
			{
				// printf("\033[A");
				free(str);
				break ;
			}
			write(fd, str, strlen(str));
			write(fd, "\n", 1);
			free(str);
		}
		exit(0);
	}
	signal(SIGINT, SIG_IGN);
	waitpid(pid, &status, 0);
	tcsetattr(0, TCSANOW, &tr);
	free(str2);
	close(fd);
	signal(SIGINT, hundlesignal);
	if (WIFSIGNALED(status))	
	{
		if (WTERMSIG(status) == SIGINT)
			write(1,"\n", 1);
		updateenv(env, "?", ft_itoa(1));
		close(fd2);
		return(NULL);
	}
	cmd = buildredir(cmd, NULL, NULL, oflag, fd2);
	return (cmd);
}

int	str_cmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	if (!s1 || !s2)
		return (1);
	while (s1[i] && s2[i])
	{
		if (s1[i] != s2[i])
			return (1);
		i++;
	}
	return (s1[i] - s2[i]);
}
void	hundlesignal(int sig)
{
	if (sig == SIGINT)
	{
		updateenv(env, "?", ft_itoa(1));
		write(1, "\n", 1);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();

	}
}


