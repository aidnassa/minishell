/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 22:51:54 by aidnassa          #+#    #+#             */
/*   Updated: 2025/06/23 16:51:25 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

// static char	*ft_strdup(char *p, char *pe)
// {
// 	size_t	n;
// 	char	*s;

// 	n = (pe - p) + 1;
// 	s = malloc(n);
// 	if (!s)
// 		return (NULL);
// 	strlcpy(s, p, n);
// 	return (s);
// }

static int	argvlen(char *argv[])
{
	int	len;

	len = 0;
	if (!argv)
		return (0);
	while (argv[len])
		len++;
	return (len);
}

static void	walkme(char *path, char **ep, char *end)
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
static char	*checkpath(char *path)
{
	struct stat	st;

	if (stat(path, &st) == -1)
		return (ERRNOENT);
	else if (!S_ISDIR(st.st_mode))
		return (ERRNODIR);
	else if (access(path, R_OK | X_OK) == -1)
		return (ERRPERM);
	return (ERRCMD);
}

static char	*error_cmd(char *path)
{
	int			n;
	char		*p;
	char		*ep;
	char		*out;

	n = 1;
	p = path;
	ep = path + strlen(path);
	while (*p == '/')
		p++;
	while (n)
	{
		walkme(path, &p, ep);
		out = checkpath(path);
		if (out != ERRCMD|| p >= ep)
			break;
	}
	return (out);
}
void	error(char *path)
{
	char *tmp;
	char *out;

	tmp = strdup(path);
	ft_putstr_fd("cd: ", 2);
	out = error_cmd(tmp);
	ft_putstr_fd(path, 2);
	ft_putstr_fd(out, 2);
	free(tmp);
}
int	cdcmd(char *argv[])
{
	int		err;
	int		argc;
	char	*oldpwd;
	char	pwd[PATH_MAX];

	argc = argvlen(argv);
	if (argc == 1)
		err = chdir(getenvvalue(env, strdup("HOME")));
	else
		err = chdir(argv[1]);
	if (err)
	{
		error(argv[1]);
		return (1);
	}
	oldpwd = getenvvalue(env, strdup("PWD"));
	getcwd(pwd, PATH_MAX);
	updateenv(env, NULL, "OLDPWD", oldpwd);
	updateenv(env, NULL, "PWD", strdup(pwd));
	return (0);
}
