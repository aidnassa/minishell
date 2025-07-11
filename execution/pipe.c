/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 17:15:42 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 17:48:09 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

extern int	g_sig;

void	run_right(t_cmd *ast)
{
	t_pipe	*pip;
	int		pipefd[2];
	int		status;
	pid_t	pid[2];

	if (!ast)
		return ;
	pip = (t_pipe *)ast;
	pip = (t_pipe *)ast;
	pipe(pipefd);
	pid[0] = fork();
	if (pid[0] == 0)
		pipe_exec((t_cmd *)pip->left, pipefd, 1);
	pid[1] = fork();
	if (pid[1] == 0)
		pipe_exec((t_cmd *)pip->right, pipefd, 0);
	close(pipefd[1]);
	close(pipefd[0]);
	waitpid(pid[0], &status, 0);
	waitpid(pid[1], &status, 0);
	if (WIFEXITED(status))
		exit(WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		exit(WTERMSIG(status));
}

void	pipe_exec(t_cmd *cmd, int *pfd, int fd)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (dup2(pfd[fd], fd) == -1)
		exit(1);
	close(pfd[0]);
	close(pfd[1]);
	if (fd)
		run_cmd(cmd);
	if (!fd)
		run_cmd2(cmd);
}

void	run_pipe(t_cmd *ast)
{
	t_pipe	*pip;
	int		pipefd[2];
	int		status;
	pid_t	pid1;
	pid_t	pid2;

	if (!ast)
		return ;
	pip = (t_pipe *)ast;
	pipe(pipefd);
	pid1 = fork();
	if (pid1 == 0)
		pipe_exec((t_cmd *)pip->left, pipefd, 1);
	pid2 = fork();
	if (pid2 == 0)
		pipe_exec((t_cmd *)pip->right, pipefd, 0);
	close(pipefd[0]);
	close(pipefd[1]);
	signal(SIGINT, SIG_IGN);
	waitpid(pid1, &status, 0);
	waitpid(pid2, &status, 0);
	if (WIFEXITED(status))
		updateenv(ast->env, "?", ft_itoa(WEXITSTATUS(status)));
	else if (WTERMSIG(status) == SIGINT) 
		g_sig = SIGINT;
}

void	run_cmd_solo(t_cmd *ast)
{
	int				status;
	pid_t			pid;
	struct termios	st;

	tcgetattr(0, &st);
	if (run_builtin_parent(ast) != -1)
		return ;
	pid = fork();
	signal(SIGINT, SIG_IGN);
	if (pid == 0)
	{
		signal(SIGQUIT, SIG_DFL);
		signal(SIGINT, SIG_DFL);
		run_cmd(ast);
	}
	waitpid(pid, &status, 0);
	tcsetattr(0, 0, &st);
	if (WIFEXITED(status))
		updateenv(ast->env, "?", ft_itoa(WEXITSTATUS(status)));
	else if (WTERMSIG(status) == SIGINT) 
		g_sig = SIGINT;
}
