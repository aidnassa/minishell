/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_cmd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 17:18:56 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 21:41:49 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

extern int	g_sig;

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
	int		n;
	char	*p;
	char	*ep;
	char	*out;

	n = 1;
	if (!ft_strchr(path, '/'))
	{
		n = 0;
		out = ERRCMD;
	}
	p = path;
	ep = path + ft_strlen(path);
	while (*p == '/')
		p++;
	while (n)
	{
		walkme(path, &p, ep);
		out = checkpath(path, p, ep);
		if (!ft_strcmp(out, ERRCMD) || p >= ep)
			break ;
	}
	hundle_error(path, out);
}

void	hundle_error(char *path, char *out)
{
	ft_putstr_fd(path, 2);
	ft_putstr_fd(out, 2);
	free(path);
	if (ft_strcmp(out, ERRCMD) || ft_strcmp(out, ERRNOENT))
		exit(127);
	exit(126);
}
