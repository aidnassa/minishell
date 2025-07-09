#include "header.h"
extern int nmb;

void	red_error(int fd, char *str)
{
	if (fd != -1)
		close(fd);
	perror(str);
	exit(1);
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
		// you need to free the old "red->f"
		char *old = red->f;
		red->f = expendenv(red->env, red->f, 0);
		free(old);
		old = red->f;
		red->f = normilize(red->f, red->f + ft_strlen(red->f));
		free(old);
		fd = open(red->f, red->oflag, 0644);
		if (file_error(red->f))
			exit(1);
	}
	old_fd = dup(red->fd);
	if (old_fd == -1)
		red_error(fd, "dup");
	if (dup2(fd, red->fd) == -1)
		red_error(fd, "dup2");
	close(fd);
	run_cmd(red->cmd);
	dup2(old_fd, red->fd);
	close(old_fd);
}

t_cmd	*buildheredoc(t_cmd *cmd, char **path, int oflag)
{
	int				fd[2];
	int				status;
	int				pid;
	struct termios	tr;

	generate_file(fd, oflag);
	tcgetattr(0, &tr);
	pid = fork();
	if (pid == 0)
		fill_herdoc(cmd->env, fd, *path);
	free(*path);
	*path = NULL;
	signal(SIGINT, SIG_IGN);
	waitpid(pid, &status, 0);
	tcsetattr(0, TCSANOW, &tr);
	close(fd[0]);
	if (WIFSIGNALED(status))
	{
		nmb = status;
		close(fd[1]);
		clean_cmd(cmd);
		return (NULL);
	}
	return (buildredir(cmd, *path, oflag, fd[1]));
}

void generate_file(int fd[2], int oflag)
{
	static int cnt = 1;
	char *path;

	path = ft_strjoin(ft_strdup("/tmp/filered"), ft_itoa(cnt));
	fd[0] = open(path, oflag, 0644);
	fd[1] = open(path, oflag, 0644);
	unlink(path);
	free(path);
	cnt ++;
}

void	fill_herdoc(t_env *env, int *fd, char *path)
{
	char *str;
	char *tmp;
	int expend;

	expend = 1;
	signal(SIGINT, SIG_DFL);
	if (ft_strchr(path, '\'') || ft_strchr(path, '"'))
	{
		tmp = path;
		path = normilize(path, path + ft_strlen(path));
		free(tmp);
		expend = 0;
	}
	while (1)
	{
		str = readline(">");
		if (!str || !ft_ft_strcmp(str, path))
			break;
		if (!expend)
			write(fd[0], str, ft_strlen(str));
		else
			expand_herdoc(env, str, fd[0]);
		write(fd[0], "\n", 1);
		free(str);
	}
	free(path);
	free(str);
	exit(0);
}

void expand_herdoc(t_env *env, char *str, int fd)
{
	char *exp;

	exp = expendenv(env, str, 1);
	if (exp)
		write(fd, exp, ft_strlen(exp));
	free(exp);
}