/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 22:13:44 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 22:14:16 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

int	isbuiltin(t_cmd *ast)
{
	int		bi;
	char	*argv;
	t_exec	*exec;
	t_redir	*redir;

	bi = 0;
	while (ast->type == REDIR)
	{
		redir = (t_redir *)ast;
		ast = redir->cmd;
	}
	exec = (t_exec *)ast;
	if (!exec || !exec->argv)
		return (bi);
	argv = exec->argv[0];
	if (!ft_strcmp(argv, "pwd") || !ft_strcmp(argv, "echo") || !ft_strcmp(argv,
			"cd") || !ft_strcmp(argv, "env") || !ft_strcmp(argv, "export")
		|| !ft_strcmp(argv, "exit") || !ft_strcmp(argv, "unset"))
		bi = 1;
	return (bi);
}
