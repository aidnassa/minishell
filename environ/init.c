/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:38:52 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 21:39:14 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_env	*newenv(char *name, char *value)
{
	t_env	*env;

	env = malloc(sizeof(t_env));
	env->name = name;
	env->value = value;
	env->next = NULL;
	return (env);
}

void	listenv(t_env *env)
{
	env = env->next;
	while (env)
	{
		ft_putstr_fd("declare -x ", 1);
		ft_putstr_fd(env->name, 1);
		if (env->value)
		{
			ft_putstr_fd("=\"", 1);
			ft_putstr_fd(env->value, 1);
			ft_putstr_fd("\"", 1);
		}
		ft_putstr_fd("\n", 1);
		env = env->next;
	}
}

void	delenv(t_env **env, char *name)
{
	t_env	*tmp;
	t_env	*next;
	t_env	*prev;

	tmp = *env;
	prev = tmp;
	while (tmp)
	{
		next = tmp->next;
		if (ft_strcmp(tmp->name, name) == 0)
		{
			if (tmp == prev)
			{
				*env = next;
				clean_env_node(tmp);
				break ;
			}
			prev->next = next;
			clean_env_node(tmp);
			break ;
		}
		prev = tmp;
		tmp = next;
	}
}

void	addenv(t_env *env, char *name, char *value)
{
	t_env	*env2;

	env2 = env;
	while (env2)
	{
		if (ft_strcmp(env2->name, name) == 0)
		{
			free(name);
			if (!value)
				return ;
			free(env2->value);
			env2->value = value;
			return ;
		}
		env2 = env2->next;
	}
	env2 = env;
	while (env2->next)
		env2 = env2->next;
	env2->next = newenv(name, value);
}

char	*getenvvalue(t_env *env, char *name)
{
	while (env)
	{
		if (ft_strcmp(env->name, name) == 0)
		{
			free(name);
			if (!env->value)
				return (NULL);
			return (ft_strdup(env->value));
		}
		env = env->next;
	}
	free(name);
	return (NULL);
}
