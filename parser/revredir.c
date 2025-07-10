/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   revredir.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 22:00:25 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 22:00:30 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

static t_cmd	*get_next_cmd(t_cmd *cmd);
static void		set_next_cmd(t_cmd *cmd, t_cmd *next);

static void	reverse_redir_chain(t_cmd **cmd)
{
	t_cmd	*head;
	t_cmd	*next;
	t_cmd	*prev;
	t_redir	*first_redir;

	head = *cmd;
	prev = NULL;
	first_redir = (t_redir *)*cmd;
	while (head->type != EXEC)
	{
		next = get_next_cmd(head);
		set_next_cmd(head, prev);
		prev = head;
		head = next;
	}
	first_redir->cmd = head;
	*cmd = prev;
}

static t_cmd	*get_next_cmd(t_cmd *cmd)
{
	t_redir	*redir;

	if (cmd->type == REDIR)
	{
		redir = (t_redir *)cmd;
		return (redir->cmd);
	}
	return (NULL);
}

static void	set_next_cmd(t_cmd *cmd, t_cmd *next)
{
	t_redir	*redir;

	if (cmd->type == REDIR)
	{
		redir = (t_redir *)cmd;
		redir->cmd = next;
	}
}

void	revredir(t_cmd **cmd)
{
	t_pipe	*pipecmd;

	if (!cmd || !*cmd)
		return ;
	if ((*cmd)->type == PIPE)
	{
		pipecmd = (t_pipe *)*cmd;
		revredir(&pipecmd->left);
		revredir(&pipecmd->right);
	}
	else if ((*cmd)->type == REDIR)
		reverse_redir_chain(cmd);
}
