/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parent.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 20:34:30 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 21:32:50 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

static void	run_cmd_b(t_cmd *ast);

static int	execute_builtin(t_exec *exec, int child)
{
	int	status;

	status = -1;
	if (!ft_strcmp(exec->argv[0], "echo"))
		status = echocmd(exec->argv);
	else if (!ft_strcmp(exec->argv[0], "export"))
		status = exportcmd(exec->env, exec->argv);
	else if (!ft_strcmp(exec->argv[0], "unset"))
		status = unsetcmd(&exec->env, exec->argv);
	else if (!ft_strcmp(exec->argv[0], "env"))
		status = envcmd(exec->env);
	else if (!ft_strcmp(exec->argv[0], "exit"))
		status = exitcmd(exec->argv, child);
	else if (!ft_strcmp(exec->argv[0], "cd"))
		status = cdcmd(exec->env, exec->argv);
	else if (!ft_strcmp(exec->argv[0], "pwd"))
		status = pwdcmd();
	return (status);
}

static int	run_exec_b(t_cmd *ast)
{
	int		status;
	t_exec	*exec;

	if (!ast)
		return (-1);
	exec = (t_exec *)ast;
	if (!exec->argv[0])
		return (-1);
	status = execute_builtin(exec, 0);
	updateenv(exec->env, "?", ft_itoa(status % 256));
	return (status);
}

void	run_red_b(t_cmd *ast)
{
	t_redir	*red;
	int		fd;
	int		old_fd;

	red = (t_redir *)ast;
	if (red->f == NULL)
		swap_fd(&fd, &red->fd);
	else
	{
		expand_red(&red->f, red->env);
		fd = open(red->f, red->oflag, 0644);
		if (file_error(red->f))
			return ;
	}
	old_fd = dup(red->fd);
	if (old_fd == -1)
		red_error(fd, "dup");
	if (dup2(fd, red->fd) == -1)
		red_error(fd, "dup2");
	close(fd);
	run_cmd_b(red->cmd);
	dup2(old_fd, red->fd);
	close(old_fd);
}

static void	run_cmd_b(t_cmd *ast)
{
	if (!ast)
		return ;
	if (ast->type == EXEC)
		run_exec_b(ast);
	else if (ast->type == REDIR)
		run_red_b(ast);
}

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

int	run_builtin_parent(t_cmd *ast)
{
	if (!isbuiltin(ast))
		return (-1);
	run_cmd_b(ast);
	return (0);
}
