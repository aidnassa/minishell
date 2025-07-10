/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 18:36:36 by aidnassa          #+#    #+#             */
/*   Updated: 2025/07/10 20:28:34 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

char	*parse_sign(char *argv, int *signe)
{
	*signe = 1;
	if (*argv == '-' || *argv == '+')
	{
		if (*argv == '-')
			*signe = -1;
		argv++;
	}
	return (argv);
}

int	validate_digits(char *argv)
{
	if (*argv == '\0' || (*argv < '0' || *argv > '9'))
		return (0);
	return (1);
}

char	*parse_number(char *argv, unsigned long *status, int *err)
{
	*status = 0;
	while (*argv >= '0' && *argv <= '9')
	{
		*status = (*argv - '0') + (*status * 10);
		if (*status > LONG_MAX)
		{
			*err = 1;
			return (argv);
		}
		argv++;
	}
	return (argv);
}

long	getstatus(char *argv, int *err)
{
	unsigned long	status;
	int				signe;

	*err = 0;
	argv = skip_whitespaces(argv);
	argv = parse_sign(argv, &signe);
	if (!validate_digits(argv))
	{
		*err = 1;
		return (0);
	}
	argv = parse_number(argv, &status, err);
	if (*err)
		return (0);
	argv = skip_whitespaces(argv);
	if (*argv != '\0')
	{
		*err = 1;
		return (0);
	}
	return ((status * signe) % 256);
}

int	exitcmd(char *argv[], int child)
{
	int		argc;
	int		err;
	long	status;

	err = 0;
	argc = argvlen(argv);
	if (!child)
		ft_putstr_fd("exit\n", 2);
	if (argc == 1)
		exit(0);
	status = getstatus(argv[1], &err);
	if (err)
	{
		ft_putstr_fd("exit: ", 2);
		ft_putstr_fd(argv[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		exit(255);
	}
	if (argc > 2)
	{
		ft_putstr_fd("exit: too many arguments\n", 2);
		return (1);
	}
	exit((status + 256) % 256);
	return (0);
}
