/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 17:27:11 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 21:31:59 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

extern int	g_sig;

void	hundlesignal(int sig)
{
	if (sig == SIGINT)
	{
		write(1, "\n", 1);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
		g_sig = SIGINT;
	}
}

void	hundl_sig(t_env *env)
{
	if (g_sig == SIGINT)
		updateenv(env, "?", ft_itoa(1));
	else
	{
		signal(SIGKILL, SIG_IGN);
		printf("\n");
		if (WTERMSIG(g_sig) == SIGINT)
			updateenv(env, "?", ft_itoa(1));
		else
			updateenv(env, "?", ft_itoa(WTERMSIG(g_sig) + 128));
	}
	g_sig = 0;
}
