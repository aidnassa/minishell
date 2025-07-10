/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:39:19 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 21:40:20 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

int	tokendol(char **name, char **p, char **pe)
{
	int		f;
	char	c;

	f = 0;
	if (ft_strlen(*name) > 1 && *name[0] == '$')
	{
		f = 1;
		*p = ++(*name);
	}
	else
		*p = (*name)++;
	while (*name[0] && *name[0] != ' ' && *name[0] != '$' && *name[0] != '=')
	{
		c = *name[0];
		(*name)++;
		if (c == '?')
			break ;
	}
	*pe = *name;
	return (f);
}

int	validname(char *name)
{
	if (*name == '\0' || (!ft_isalpha(*name) && *name != '_'))
		return (0);
	while (*name && ((*name >= 'a' && *name <= 'z') || (*name >= 'A'
				&& *name <= 'Z') || (*name >= '0' && *name <= '9')
			|| *name == '_'))
	{
		name++;
		if (*name == '\0')
			return (1);
	}
	return (0);
}

int	envlen(t_env *env)
{
	int		len;
	t_env	*tmp;

	len = 0;
	if (!env)
		return (len);
	tmp = env->next;
	while (tmp)
	{
		len++;
		tmp = tmp->next;
	}
	return (len);
}

char	**env_to_arr(t_env *env)
{
	int		len;
	int		i;
	char	**arr;
	t_env	*tmp;

	if (!env)
		return (NULL);
	i = -1;
	len = envlen(env);
	tmp = env->next;
	arr = malloc(sizeof(char *) * (len + 1));
	while (++i < len)
	{
		arr[i] = ft_strdup(tmp->name);
		if (tmp->value)
		{
			arr[i] = ft_strjoin(arr[i], ft_strdup("="));
			arr[i] = ft_strjoin(arr[i], ft_strdup(tmp->value));
		}
		tmp = tmp->next;
	}
	arr[len] = NULL;
	return (arr);
}
