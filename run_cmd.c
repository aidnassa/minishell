#include "header.h"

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
		signal(SIGINT, SIG_DFL);
		dup2(pipefd[1], 1);
		close(pipefd[0]);
		close(pipefd[1]);
		run_cmd((t_cmd *)pip->left);
	}
    pid2 = fork();
    if (pid2 == 0)
    {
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
		dup2(pipefd[1], 1);
		close(pipefd[0]);
		close(pipefd[1]);
		run_cmd((t_cmd *)pip->left);
	}
    pid2 = fork();
    if (pid2 == 0)
    {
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
		updateenv(env, NULL, "?", ft_itoa(WEXITSTATUS(status)));
	else
		updateenv(env, NULL, "?", ft_itoa(WTERMSIG(status) + 128));
	signal(SIGINT, hundlesignal);
}
int isbuiltin(t_cmd *ast)
{
	t_redir *redir;
	t_exec *exec;
	int	status;
	
	exec = (t_exec *)ast;
	if (ast->type == REDIR)
	{
		redir = (t_redir *)ast;
		exec = (t_exec *) redir->cmd;
	}
	status = -1;
	if (!strcmp(exec->argv[0], "echo"))
		status = 1;
	else if (!strcmp(exec->argv[0], "export"))
		status = 1;
	else if (!strcmp(exec->argv[0], "unset"))
		status = 1;
	else if (!strcmp(exec->argv[0], "env"))
		status = 1;
	else if (!strcmp(exec->argv[0], "exit"))
		status = 1;
	else if (!strcmp(exec->argv[0], "cd"))
		status = 1;
	return (status);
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
	return (status);
}
int	execute_builtin_redir(t_cmd *ast)
{
	int	status;
	int		fd;
	int		old_fd;
	t_redir	*red;

	red = (t_redir *)ast;
	if (red->f == NULL)
	{
		fd = red->fd;
		red->fd = 0;
	}
	else
		fd = open(red->f, red->oflag, 0644);
	old_fd = dup(red->fd);
	if (fd == -1)
	{
		perror("open");
		return (-1);
	}
	if (dup2(fd, red->fd) == -1)
	{
		close(fd);
		perror("dup2");
		return (-1);
	}
	close(fd);
	status = execute_buitin((t_exec *) red->cmd);
	dup2(old_fd, red->fd);
	return (status);
}

int	run_builtin_cmd(t_cmd *ast, int child)
{
	int		status;
	t_exec	*exec;

	if (!isbuiltin(ast))
		return (-1);
	if (ast->type == REDIR)
		return (execute_builtin_redir(ast));
	exec = (t_exec *) ast;
	status = execute_buitin(exec);
	if (status != -1)
	{
		updateenv(env, NULL, "?", ft_itoa(status % 255));
		if (child)
			exit(status);
	}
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
	char	*path;
	t_exec	*exec;

	if (!ast)
		return ;
	exec = (t_exec *)ast;
	if (!exec->argv[0])
		return ;
	run_builtin_cmd(ast, 1); // of-course this is running in child
	if (strchr(exec->argv[0], '/') || exec->argv[0][0] == '.')
		path = strdup(exec->argv[0]);
	else
		path = get_path(exec->argv[0]);
	execve(path, exec->argv, NULL);
	error_cmd(path);
}

char	*get_path(char *str)
{
	char		*path;
	char		**paths;
	int			i;
	int			flag;
	char		*rtn;
	struct stat	fileStat;

	i = 0;
	path = getenvvalue(env, strdup("PATH"));
	paths = ft_split(path, ':');
	while (paths[i])
	{
		rtn = str_cat(paths[i], str);
		flag = stat(rtn, &fileStat);
		if (flag == 0)
			return (rtn);
		free(rtn);
		i++;
	}
	return (str);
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
	rtn = malloc(len + 2);
	if (!rtn)
		return (NULL);
	i = 0;
	while (dst[i])
	{
		rtn[i] = dst[i];
		i++;
	}
	rtn[i++] = '/';
	j = 0;
	while (src[j])
		rtn[i++] = src[j++];
	rtn[len + 1] = '\0';
	return (rtn);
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
		fd = open(red->f, red->oflag, 0644);
	old_fd = dup(red->fd);
	if (fd == -1)
		return (perror("open"));
	if (dup2(fd, red->fd) == -1)
	{
		close(fd);
		return (perror("dup2"));
	}
	close(fd);
	run_cmd(red->cmd);
	dup2(old_fd, red->fd);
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
t_cmd	*buildheredoc(t_cmd *cmd, char *s, char *e, int oflag)
{
	char	*str;
	int		fd;
	int		fd2;

	s = ft_strdup(s, e);
	fd = open("/tmp/filered", oflag, 0644);
	fd2 = open("/tmp/filered", oflag, 0644);
	unlink("/tmp/filered");
	while (1)
	{
		str = readline(">");
		if (!str || !str_cmp(str, s))
		{
			free(str);
			break ;
		}
		write(fd, str, strlen(str));
		write(fd, "\n", 1);
		free(str);
	}
	close(fd);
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
		write(1, "\n", 1);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
		// sigc = 0;
	}
}
