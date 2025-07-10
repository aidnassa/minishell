/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsepipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:59:54 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 22:00:00 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_cmd	*parsepipe(t_env *env, char **pb, char *ep)
{
	t_cmd	*cmd;

	cmd = parseexec(env, pb, ep);
	if (!cmd)
		return (NULL);
	if (peek(pb, ep, "|"))
	{
		gettoken(pb, ep, 0, 0);
		if (!(**pb) || **pb == '|' || (cmd->type == EXEC
				&& ((t_exec *)cmd)->argv == NULL))
		{
			ft_putstr_fd("syntax error near unexpected token `|'\n", 2);
			updateenv(env, "?", ft_itoa(258));
			return (clean_cmd(cmd), NULL);
		}
		cmd = buildpipe(env, cmd, parsepipe(env, pb, ep));
	}
	return (cmd);
}
