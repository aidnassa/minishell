/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 17:40:27 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 17:41:19 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

extern int	g_sig;

void	run_cmd(t_cmd *ast)
{
	if (!ast)
		return ;
	if (ast->type == EXEC)
		run_exec(ast);
	else if (ast->type == REDIR)
		run_red(ast);
	else if (ast->type == PIPE)
		run_pipe(ast);
}

void	run_cmd2(t_cmd *ast)
{
	if (!ast)
		return ;
	if (ast->type == EXEC)
		run_exec(ast);
	else if (ast->type == REDIR)
		run_red(ast);
	else if (ast->type == PIPE)
		run_right(ast);
}

int	execute_buitin(t_exec *exec, int child)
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

void	run_exec(t_cmd *ast)
{
	int		status;
	char	*path;
	char	**envp;
	t_exec	*exec;

	exec = (t_exec *)ast;
	if (!exec || !exec->argv)
		exit(0);
	status = execute_buitin(exec, 1);
	if (status != -1)
		exit(status);
	if (ft_strchr(exec->argv[0], '/') || (exec->argv[0][0] == '.'))
		path = ft_strdup(exec->argv[0]);
	else
		path = get_path(ast->env, exec->argv[0]);
	free(exec->argv[0]);
	exec->argv[0] = path;
	envp = env_to_arr(ast->env);
	execve(path, exec->argv, envp);
	free_arg(envp);
	error_cmd(path);
}

char	*get_path(t_env *env, char *str)
{
	char		*path;
	char		**paths;
	int			i;
	struct stat	st;

	i = -1;
	if (str && *str == 0)
		return (ft_strdup(str));
	path = getenvvalue(env, ft_strdup("PATH"));
	paths = ft_splitv2(path, ':');
	free(path);
	while (paths && paths[++i])
	{
		path = ft_strjoin(ft_strdup(paths[i]), ft_strdup("/"));
		path = ft_strjoin(path, ft_strdup(str));
		if (!stat(path, &st) && (st.st_mode & S_IXUSR))
		{
			free_arg(paths);
			return (path);
		}
		free(path);
	}
	free_arg(paths);
	return (ft_strdup(str));
}
