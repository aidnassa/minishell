/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environ.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/11 13:27:10 by aidnassa          #+#    #+#             */
/*   Updated: 2025/07/05 22:47:28 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

void	appendenv(t_env **env, t_env *new)
{
	t_env	*tmp;

	if (!new)
		return ;
	tmp = *env;
	if (!tmp)
	{
		*env = new;
		return ;
	}
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

t_env	*preenv(char *envp[])
{
	int		i;
	char	**nv;
	t_env	*new;

	i = -1;
	new = NULL;
	if (!envp)
		return (0);
	appendenv(&new, newenv(ft_strdup("?"), ft_strdup("0")));
	while (envp && envp[++i])
	{
		nv = ft_splitv2(envp[i], '=');
		if (nv && nv[0] && nv[1])
			appendenv(&new, newenv(ft_strdup(nv[0]), ft_strdup(nv[1])));
		free_arg(nv);
	}
	return (new);
}


int	updateenv(t_env *env, char *name, char *value)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (!ft_strcmp(tmp->name, name))
		{
			free(tmp->value);
			tmp->value = value;
			return (0);
		}
		tmp = tmp->next;
	}
	appendenv(&env, newenv(ft_strdup(name), value));
	return (1);
}