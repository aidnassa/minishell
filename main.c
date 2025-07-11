/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:32:03 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/11 18:11:53 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

int		g_sig;

t_cmd	*parseline(t_env *env, char *s)
{
	char	*pe;
	t_cmd	*cmd;

	pe = s + ft_strlen(s);
	cmd = getcmd(env, &s, pe);
	return (cmd);
}

char	*ft_readline(t_env *env)
{
	char	*s;

	signal(SIGINT, hundlesignal);
	if (WTERMSIG(g_sig))
		hundl_sig(env);
	s = readline("$ ");
	if (WTERMSIG(g_sig))
		hundl_sig(env);
	return (s);
}

void	empty_line(t_env *env)
{
	int		rt;
	char	*tmp;

	clear_history();
	ft_putstr_fd("exit\n", 2);
	tmp = getenvvalue(env, ft_strdup("?"));
	rt = ft_atoi(tmp);
	free(tmp);
	clean_env(env);
	exit(rt % 256);
}

void	parse_and_execute(t_env *env, char *s)
{
	t_cmd	*ast;

	ast = parseline(env, s);
	if (!ast)
		return ;
	if (ast->type != PIPE)
		run_cmd_solo(ast);
	else
		run_cmd(ast);
	clean_cmd(ast);
}

int	main(int argc, char *argv[], char *envp[])
{
	char	*s;
	t_env	*env;

	(void)argc;
	(void)argv;
	env = preenv(envp);
	rl_catch_signals = 0;
	signal(SIGQUIT, SIG_IGN);
	while (1)
	{
		s = ft_readline(env);
		if (!s)
			empty_line(env);
		else if (s[0])
		{
			add_history(s);
			parse_and_execute(env, s);
		}
		free(s);
	}
	return (0);
}
