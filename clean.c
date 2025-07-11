/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:26:21 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 21:27:15 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

void	clean_cmd(t_cmd *cmd);

void	clean_env_node(t_env *node)
{
	if (!node)
		return ;
	free(node->name);
	free(node->value);
	free(node);
}

void	clean_env(t_env *env)
{
	t_env	*tmp;
	t_env	*next;

	tmp = env;
	while (tmp)
	{
		next = tmp->next;
		clean_env_node(tmp);
		tmp = next;
	}
	env = NULL;
}

void	clean_exec(t_exec *exec)
{
	int	i;

	i = -1;
	if (!exec)
		return ;
	while (exec->argv && exec->argv[++i])
		free(exec->argv[i]);
	free(exec->argv);
	free(exec);
	exec = NULL;
}

void	clean_redir(t_redir *redir)
{
	if (!redir)
		return ;
	if (redir->f == NULL)
		close(redir->fd);
	free(redir->f);
	clean_cmd(redir->cmd);
	free(redir);
	redir = NULL;
}

void	clean_cmd(t_cmd *cmd)
{
	if (!cmd)
		return ;
	printf("clean_cmd: [%p][%d]\n", cmd, cmd->type);
	if (cmd->type == EXEC)
		clean_exec((t_exec *)cmd);
	else if (cmd->type == REDIR)
		clean_redir((t_redir *)cmd);
	else if (cmd->type == PIPE)
	{
		clean_cmd(((t_pipe *)cmd)->left);
		clean_cmd(((t_pipe *)cmd)->right);
		free(cmd);
	}
	cmd = NULL;
}
