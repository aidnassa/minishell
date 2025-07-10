/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 22:00:44 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 22:20:21 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

int	peek(char **ps, char *es, char *tokn)
{
	char	*s;

	s = *ps;
	while (s < es && ft_strchr(WHITESPACES, *s))
		s++;
	*ps = s;
	return (*s && ft_strchr(tokn, *s));
}

int	envonly(char *s1)
{
	if (!ft_strchr(s1, '\'') && !ft_strchr(s1, '"'))
		return (1);
	return (0);
}

char	**append_argv(char **argv, char *arg)
{
	int		i;
	int		v;
	char	**tmp;

	i = 0;
	if (!arg)
		return (argv);
	while (argv && argv[i])
		i++;
	tmp = malloc(sizeof(char *) * (i + 2));
	v = 0;
	while (argv && argv[v])
	{
		tmp[v] = ft_strdup(argv[v]);
		free(argv[v]);
		v++;
	}
	tmp[v] = ft_strdup(arg);
	tmp[v + 1] = NULL;
	free(argv);
	free(arg);
	return (tmp);
}

t_cmd	*getcmd(t_env *env, char **pb, char *ep)
{
	t_pipe	*p;
	t_cmd	*cmd;

	cmd = parsepipe(env, pb, ep);
	if (!cmd || *pb != ep)
		return (clean_cmd(cmd), NULL);
	if (cmd->type == PIPE)
	{
		p = (t_pipe *)cmd;
		while (p->right && p->right->type == PIPE)
			p = (t_pipe *)p->right;
		if (!p->right)
			return (clean_cmd(cmd), NULL);
	}
	revredir(&cmd);
	return (cmd);
}
