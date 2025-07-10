/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:36:08 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 21:36:41 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

int	tokenenv(char *envp, char **name, char **end, char **value)
{
	*name = envp;
	while (*envp && *envp != '=')
		envp++;
	*end = envp;
	if (*envp == '=')
		envp++;
	*value = envp;
	return (0);
}

void	err_ident(char *name, char *value, char *es)
{
	ft_putstr_fd("export: `", 2);
	ft_putstr_fd(name, 2);
	if (es)
	{
		ft_putstr_fd("=", 2);
		ft_putstr_fd(value, 2);
	}
	ft_putstr_fd("': not a valid identifier\n", 2);
	free(name);
}

int	_setenv(t_env *env, char *argv[])
{
	int		i;
	int		err;
	char	*name;
	char	*end;
	char	*value;

	i = 0;
	err = 0;
	while (argv[++i])
	{
		tokenenv(argv[i], &name, &end, &value);
		name = ft_strdupv2(name, end);
		if (!validname(name))
		{
			err = 1;
			err_ident(name, value, ft_strchr(argv[i], '='));
			continue ;
		}
		if (ft_strchr(argv[i], '='))
			value = ft_strdup(value);
		else
			value = NULL;
		addenv(env, name, value);
	}
	return (err);
}

int	exportcmd(t_env *env, char *argv[])
{
	int	argc;

	argc = argvlen(argv);
	if (argc == 1)
		listenv(env);
	if (argc > 1)
		return (_setenv(env, argv));
	return (0);
}
