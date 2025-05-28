/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 22:51:54 by aidnassa          #+#    #+#             */
/*   Updated: 2025/05/26 17:46:59 by aidnassa         ###   ########.fr       */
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
	ft_putstr_fd(": No such file or directory\n", 1);
}
int	cdcmd(char *argv[])
{
	int err;
	int	argc;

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
	return (0);
}
