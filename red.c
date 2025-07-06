#include "header.h"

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
		red->f = expendenv(env, red->f);
		red->f = normilize(red->f, red->f + strlen(red->f));
		fd = open(red->f, red->oflag, 0644);
		if (file_error(red->f))
			exit(1);
	}
	old_fd = dup(red->fd);
	if (fd == -1)
		red_error(fd, "open");
	if (dup2(fd, red->fd) == -1)
		red_error(fd, "");
	close(fd);
	run_cmd(red->cmd);
	dup2(old_fd, red->fd);
	close(old_fd);
}

t_cmd	*buildheredoc(t_cmd *cmd, char *s, char *e, int oflag)
{
	char			*str;
	char			*path;
	static int		cnt;
	char			*str2;
	int				fd;
	int				fd2;
	int				status;
	int				pid;
	struct termios	tr;

	cnt = 1;
	str2 = ft_strdup(s, e);
	path = ft_strjoin(strdup("/tmp/filered"), ft_itoa(cnt));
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
        int expend = 1;
        if (strchr(str2, '\'') || strchr(str2, '"'))
        {
            // free old str2
            str2 = normilize(str2, str2 + strlen(str2));
            expend = 0;
        }
		while (1)
		{
			str = readline(">");
			if (!str || !str_cmp(str, str2))
			{
				// printf("\033[A");
				free(str);
				break ;
			}
            if (!expend)
			    write(fd, str, strlen(str));
            else
            {
                char *exp = expendenv(env, str);
                write(fd, exp, strlen(exp));
                free(exp);
            }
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
			write(1, "\n", 1);
		updateenv(env, "?", ft_itoa(1));
		close(fd2);
		return (NULL);
	}
	cmd = buildredir(cmd, NULL, NULL, oflag, fd2);
	return (cmd);
}
