/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parseredir.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 22:00:08 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 22:00:12 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_cmd	*parseredir(t_env *env, t_cmd *cmd, char **pb, char *pe)
{
	int		tkn;
	char	*s;
	char	*e;
	char	*fn;

	while (cmd && peek(pb, pe, "<>"))
	{
		tkn = gettoken(pb, pe, 0, 0);
		if (gettoken(pb, pe, &s, &e) != 'x')
		{
			ft_putstr_fd("syntax error\n", 2);
			updateenv(env, "?", ft_itoa(258));
			return (clean_cmd(cmd), NULL);
		}
		fn = ft_strdupv2(s, e);
		if (tkn == '<')
			cmd = buildredir(cmd, fn, O_RDONLY, 0);
		else if (tkn == '>')
			cmd = buildredir(cmd, fn, O_WRONLY | O_CREAT | O_TRUNC, 1);
		else if (tkn == '+')
			cmd = buildredir(cmd, fn, O_WRONLY | O_CREAT | O_APPEND, 1);
		else if (tkn == '-')
			cmd = buildheredoc(cmd, &fn, O_CREAT | O_RDWR);
	}
	return (cmd);
}
