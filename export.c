/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/11 13:27:10 by aidnassa          #+#    #+#             */
/*   Updated: 2025/05/11 22:47:57 by aidnassa         ###   ########.fr       */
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
	if (*name != '$')
		return (name);
	name++;
	while (env)
	{
		if (!strcmp(env->name, name))
			return (expandenv(env, env->value));
		env = env->next;
	}
	return ("");
}

void	addenv(t_env **env, char *p)
{
	char	*name;
	t_env	*tmp;

	name = p;
	tmp = *env;
	while (*p && *p != '=')
		p++;
	if (*p == '\0')
		return ;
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
				return ;
			}
			tmp = tmp->next;
		}
		if (!strcmp(tmp->name, name))
			tmp->value = p;
		else
			tmp->next = newenv(name, expandenv(tmp, p));
	}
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
void	_setenv(t_env *env, char argc, char *argv[])
{
	int	i;
	
	i = 0;
	while (++i < argc)
		addenv(&env, argv[i]);
	listenv(env);
}

int	main(int argc, char *argv[], char *envp[])
{
	t_env	*env;

	env = NULL; //preenv(envp);
	if (argc == 1)
	{
		listenv(env);
		return (0);
	}
	_setenv(env, argc, argv);
	return (0);
}
