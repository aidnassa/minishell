/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buildcmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:56:58 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 21:57:07 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_cmd	*buildexec(t_env *env)
{
	t_exec	*cmd;

	cmd = malloc(sizeof(t_exec));
	ft_memset(cmd, 0, sizeof(t_exec));
	cmd->type = EXEC;
	cmd->env = env;
	printf("build_exec: [%p]\n", cmd);
	return ((t_cmd *)cmd);
}

t_cmd	*buildredir(t_cmd *cmd, char *f, int oflag, int fd)
{
	t_redir	*rcmd;

	rcmd = malloc(sizeof(t_redir));
	rcmd->type = REDIR;
	rcmd->cmd = cmd;
	rcmd->f = f;
	rcmd->oflag = oflag;
	rcmd->fd = fd;
	rcmd->env = cmd->env;
	printf("build_redir: [%p]\n", rcmd);
	return ((t_cmd *)rcmd);
}

t_cmd	*buildpipe(t_env *env, t_cmd *left, t_cmd *right)
{
	t_pipe	*cmd;

	cmd = malloc(sizeof(t_pipe));
	cmd->type = PIPE;
	cmd->left = left;
	cmd->right = right;
	cmd->env = env;
	printf("build_pipe: [%p]\n", cmd);
	return ((t_cmd *)cmd);
}
