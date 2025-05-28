/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 18:36:36 by aidnassa          #+#    #+#             */
/*   Updated: 2025/05/25 22:13:07 by aidnassa         ###   ########.fr       */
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

long	getstatus(char *argv, int *err)
{
	unsigned long	status;
	int				signe;

	status = 0;
	signe = 1;
	while (*argv && strchr(whitespaces, *argv))
			argv++;
	if (*argv == '-' || *argv == '+')
	{
		if (*argv == '-')
			signe = -1;
		argv++;
	}
	if (*argv == '\0' || (*argv <= '0' && *argv >= '9'))
	{
		*err = 1;
		return (0);
	}
	while (*argv >= '0' && *argv <= '9')
	{
		status = (*argv - '0') + (status * 10);
		if (status > LONG_MAX)
		{
			*err = 1;
			return (0);
		}
		argv++;
	}
	while (*argv && strchr(whitespaces, *argv))
			argv++;
	if (*argv != '\0')
	{
		*err = 1;
		return (0);
	}
	return ((status * signe) % 256);
}

// FIX: numeric argument first then too many argument
// when both error take place
int	exitcmd(char *argv[])
{
	int		argc;
	int		err;
	long	status;

	err = 0;
	argc = argvlen(argv);
	if (argc > 2)
	{
		ft_putstr_fd("exit: too many arguments\n", 2);
		return (255);
	}
	if (argc == 1)
		return (0);
	status = getstatus(argv[1], &err);
	if (err)
	{
		ft_putstr_fd("exit: ", 2);
		ft_putstr_fd(argv[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		return (255);
	}
	return ((status + 256) % 256);
}
