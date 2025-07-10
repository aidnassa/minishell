/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   red.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 17:14:20 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 17:15:09 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

extern int	g_sig;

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
		swap_fd(&fd, &red->fd);
	else
	{
		expand_red(&red->f, red->env, red->oflag);
		fd = open(red->f, red->oflag, 0644);
		printf("file now is: [%s]\n", red->f);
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

void	swap_fd(int *fd, int *rfd)
{
	*fd = *rfd;
	*rfd = 0;
}

void	expand_red(char **file, t_env *env, int oflag)
{
	char	*tmp;

	tmp = *file;
	*file = expendenv(env, *file, 0);
	free(tmp);
	tmp = *file;
	*file = normilize(tmp, tmp + ft_strlen(tmp));
	free(tmp);
}
