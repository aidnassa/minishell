/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parseexec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:58:30 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 21:59:46 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

static int		handle_token_expansion(t_env *env, char *s, char *e,
					t_exec *cmd);
static int		expand_multiple_args(char *s2, t_exec *cmd);
static int		expand_single_arg(char *s2, t_exec *cmd);

static int	process_token(t_env *env, char **pb, char *ep, t_exec *cmd)
{
	int		tkn;
	char	*s;
	char	*e;

	tkn = gettoken(pb, ep, &s, &e);
	if (tkn == -1)
		return (-1);
	if (!tkn || tkn != 'x')
		return (0);
	return (handle_token_expansion(env, s, e, cmd));
}

static int	handle_token_expansion(t_env *env, char *s, char *e, t_exec *cmd)
{
	char	*s1;
	char	*s2;
	int		result;

	s1 = ft_strdupv2(s, e);
	s2 = expendenv(env, s1, 0);
	if (ft_strcmp(s1, s2) != 0 && envonly(s1))
		result = expand_multiple_args(s2, cmd);
	else
		result = expand_single_arg(s2, cmd);
	free(s1);
	free(s2);
	return (result);
}

static int	expand_multiple_args(char *s2, t_exec *cmd)
{
	char	*s22;
	char	**s23;
	int		i;

	s22 = normilize(s2, s2 + ft_strlen(s2));
	s23 = ft_splitv2(s22, ' ');
	i = -1;
	while (s23 && s23[++i])
		cmd->argv = append_argv(cmd->argv, s23[i]);
	free(s23);
	free(s22);
	return (1);
}

static int	expand_single_arg(char *s2, t_exec *cmd)
{
	char	*normalized;

	normalized = normilize(s2, s2 + ft_strlen(s2));
	cmd->argv = append_argv(cmd->argv, normalized);
	return (1);
}

t_cmd	*parseexec(t_env *env, char **pb, char *ep)
{
	int		idx;
	int		r;
	t_cmd	*rcmd;
	t_exec	*cmd;

	idx = 0;
	rcmd = buildexec(env);
	if (!rcmd)
		return (NULL);
	cmd = (t_exec *)rcmd;
	rcmd = parseredir(env, rcmd, pb, ep);
	if (!rcmd)
		return (NULL);
	while (rcmd && !peek(pb, ep, "|"))
	{
		if (idx++ > MAX_ARG)
			return (clean_cmd(rcmd), NULL);
		r = process_token(env, pb, ep, cmd);
		if (r == -1)
			return (updateenv(env, "?", ft_itoa(258)), clean_cmd(rcmd), NULL);
		if (!r)
			break ;
		rcmd = parseredir(env, rcmd, pb, ep);
	}
	return (rcmd);
}
