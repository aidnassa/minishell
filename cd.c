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

void	error(char *path)
{
	ft_putstr_fd("cd: ", 2);
	ft_putstr_fd(path, 2);
	ft_putstr_fd(": No such file or directory\n", 2);
}
int	cdcmd(char *argv[])
{
	int		err;
	int		argc;
	char	*oldpwd;
	char	pwd[PATH_MAX];

	argc = argvlen(argv);
	if (argc == 1)
		err = chdir(getenv("HOME"));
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
