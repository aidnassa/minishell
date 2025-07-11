/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 17:27:11 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/11 18:15:02 by aqrafi           ###   ########.fr       */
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
	else if (g_sig == SIGQUIT)
		updateenv(env, "?", ft_itoa(131));
	g_sig = 0;
}

void	update_sig(int status)
{
	if (WTERMSIG(status) == SIGINT)
		g_sig = SIGINT;
	else if (WTERMSIG(status) == SIGQUIT)
		g_sig = SIGQUIT;
	printf("\n");
}
