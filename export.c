/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/11 13:27:10 by aidnassa          #+#    #+#             */
/*   Updated: 2025/05/16 22:43:02 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct s_env t_env;
typedef	struct s_env
{
	char	*name;
	char	*value;
	t_env 	*next;
} t_env;

t_env	*newenv(char *name, char *value)
{
	t_env	*env;
	
	env = malloc(sizeof(t_env));
	env->name = name;
	env->value = value;
	env->next = NULL;
	return (env);
}

char *expandenv(t_env *env, char *name)
{
	char *value;

	value = name;
	if (*name != '$')
		return (name);
	name++;
	while (env)
	{
		if (!strcmp(env->name, name))
			return (expandenv(env, env->value));
		env = env->next;
	}
	return (value);
}

int	addenv(t_env **env, char *p)
{
	char	*name;
	t_env	*tmp;

	name = p;
	tmp = *env;
	while (*p && *p != '=')
	{
		if (*p == ' ')
			return (1);
		p++;
	}
	if (*p == '\0')
		return (0);
	if (*p == '=')
		*p++ = 0;
	if (!*env)
		*env = newenv(name, p);
	else
	{
		while (tmp->next)
		{
			if (!strcmp(tmp->name, name))
			{
				tmp->value = p;
				return (0);
			}
			tmp = tmp->next;
		}
		if (!strcmp(tmp->name, name))
			tmp->value = expandenv(tmp, p);
		else
			tmp->next = newenv(name, expandenv(tmp, p));
	}
	return (0);
}

t_env	*preenv(char **envp)
{
	int i;
	int	len;
	t_env	*env;

	i = -1;
	len = 0;
	env = NULL;
	while (envp[len])
		len++;
	while (++i < len)
		addenv(&env, envp[i]);
	return (env);
}

void	listenv(t_env *env)
{
	while (env)
	{
		printf("%s=%s\n", env->name, env->value);
		env = env->next;
	}
}
int	_setenv(t_env *env, char argc, char *argv[])
{
	int	i;
	int	err;
	
	i = 0;
	err = 0;
	while (++i < argc)
		err += addenv(&env, argv[i]);
	listenv(env);
	return (err);
}

int	main(int argc, char *argv[], char *envp[])
{
	t_env	*env;

	(void)envp;
	//env = preenv(envp);
	env = NULL;
	if (argc == 1)
	{
		listenv(env);
		return (0);
	}
	if (_setenv(env, argc, argv))
		return (1);
	return (0);
}
