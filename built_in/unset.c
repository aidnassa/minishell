/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:36:49 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 21:37:08 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

int	_unsetenv(t_env **env, char *argv[])
{
	int	i;
	int	err;

	i = 0;
	err = 0;
	while (argv[++i])
	{
		if (!validname(argv[i]))
		{
			err = 1;
			ft_putstr_fd("unset: `", 2);
			ft_putstr_fd(argv[i], 2);
			ft_putstr_fd("' not a valid identifier\n", 2);
			continue ;
		}
		delenv(env, argv[i]);
	}
	return (err);
}

int	unsetcmd(t_env **env, char *argv[])
{
	int	argc;

	argc = argvlen(argv);
	if (argc > 1)
		return (_unsetenv(env, argv));
	return (0);
}
