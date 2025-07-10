/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expender.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:38:05 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 23:52:57 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

char	yesno(char *tmp, char *se)
{
	char	c;

	c = '\0';
	while (tmp <= se)
	{
		c = *tmp;
		if (c == '"' || c == '\'')
		{
			tmp++;
			while (tmp <= se && *tmp != c)
				tmp++;
			if (*tmp != c)
				return (c);
		}
		tmp++;
	}
	return (c);
}

void	process_dollar_helper(t_env *env, t_ah *ah, char **tmp, char **str)
{
	if (*(ah->se) == '?')
	{
		(*tmp)++;
		*str = ft_strjoin(*str, getenvvalue(env, ft_strdup("?")));
	}
	else
	{
		if (!ah->heredoc)
			*str = ft_strjoin(*str, ft_strdup("\""));
		*str = ft_strjoin(*str, getenvvalue(env, ft_strdupv2(ah->se, ah->ee)));
		if (!ah->heredoc)
			*str = ft_strjoin(*str, ft_strdup("\""));
	}
}

void	process_dollar(t_env *env, t_ah *ah, char **tmp, char **str)
{
	int		yes;
	char	*sse;

	ah->se = ft_strchr(*tmp, '$');
	*str = ft_strjoin(*str, ft_strdupv2(*tmp, ah->se));
	yes = yesno(ah->argv, ah->se);
	sse = ah->se;
	*tmp = ++(ah->se);
	if (*(ah->se) && (*(ah->se) >= '0' && *(ah->se) <= '9'))
	{
		(*tmp)++;
		return ;
	}
	while (*tmp[0] && (ft_isalpha(*tmp[0]) || *tmp[0] == '_'))
		(*tmp)++;
	ah->ee = *tmp;
	if (ah->se == *tmp && *tmp[0] != '?' && (*tmp[0] == '\0' 
			|| (!ft_isalpha(*tmp[0]) && *tmp[0] != '_')))
		*str = ft_strjoin(*str, ft_strdup("$"));
	else if (!ah->heredoc && yes == '\'' && yes != '?')
		*str = ft_strjoin(*str, ft_strdupv2(sse, ah->ee));
	else
		process_dollar_helper(env, ah, tmp, str);
}

char	*expendenv(t_env *env, char *argv, int heredoc)
{
	char	*tmp;
	char	*str;
	t_ah	ah;

	str = NULL;
	ah.heredoc = heredoc;
	ah.argv = argv;
	ah.se = NULL;
	ah.ee = NULL;
	tmp = argv;
	while (!tmp || *tmp)
	{
		if (ft_strchr(tmp, '$'))
			process_dollar(env, &ah, &tmp, &str);
		else
		{
			str = ft_strjoin(str, ft_strdup(tmp));
			break ;
		}
	}
	return (str);
}
