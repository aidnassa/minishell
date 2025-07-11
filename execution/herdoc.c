/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   herdoc.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 17:07:57 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/11 17:53:09 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

extern int	g_sig;

t_cmd	*buildheredoc(t_cmd *cmd, char **path, int oflag)
{
	int				fd[2];
	int				status;
	int				pid;
	char			*tmp;
	struct termios	tr;

	tmp = NULL;
	generate_file(fd, oflag);
	tcgetattr(0, &tr);
	pid = fork();
	if (pid == 0)
		fill_herdoc(cmd->env, fd, *path, tmp = NULL);
	free(*path);
	*path = NULL;
	signal(SIGINT, SIG_IGN);
	waitpid(pid, &status, 0);
	tcsetattr(0, TCSANOW, &tr);
	close(fd[0]);
	if (WIFSIGNALED(status))
	{
		update_sig(status);
		close(fd[1]);
		return (clean_cmd(cmd), NULL);
	}
	return (buildredir(cmd, *path, oflag, fd[1]));
}

void	generate_file(int fd[2], int oflag)
{
	static int	cnt;
	char		*path;

	cnt = 1;
	path = ft_strjoin(ft_strdup("/tmp/filered"), ft_itoa(cnt));
	fd[0] = open(path, oflag, 0644);
	fd[1] = open(path, oflag, 0644);
	unlink(path);
	free(path);
	cnt++;
}

void	fill_herdoc(t_env *env, int *fd, char *path, char *tmp)
{
	char	*str;
	int		expend;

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
		if (!str || !ft_strcmp(str, path))
			break ;
		if (!expend)
			write(fd[0], str, ft_strlen(str));
		else
			expand_herdoc(env, str, fd[0]);
		write(fd[0], "\n", 1);
		free(str);
	}
	end_fill(path, str);
}

void	end_fill(char *path, char *str)
{
	free(path);
	free(str);
	exit(0);
}

void	expand_herdoc(t_env *env, char *str, int fd)
{
	char	*exp;

	exp = expendenv(env, str, 1);
	if (exp)
		write(fd, exp, ft_strlen(exp));
	free(exp);
}
