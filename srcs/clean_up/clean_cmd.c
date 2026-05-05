/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_cmd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 13:44:02 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 12:10:36 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "memory.h"

void	free_redir(t_redir *redir)
{
	t_redir	*read;

	read = redir;
	while (read)
	{
		redir = read->next;
		free_array(read->target);
		free(read);
		read = redir;
	}
}

void	free_cmd_nopipe(t_cmd *cmd)
{
	t_cmd	*tmp;

	while (cmd)
	{
		free_redir(cmd->redir);
		free_array(cmd->content);
		cmd->content = NULL;
		tmp = cmd;
		cmd = cmd->next;
		free(tmp);
	}	
}

void	free_cmd_piped(t_cmd *cmd)
{
	if (!cmd)
		return ;
	free_cmd_piped(cmd->left);
	free_cmd_piped(cmd->next);
	free_redir(cmd->redir);
	free_array(cmd->content);
	free(cmd);
}

void	free_cmd(t_cmd *cmd)
{
	if (cmd && cmd->type == PIPE)
		free_cmd_piped(cmd);
	else
		free_cmd_nopipe(cmd);
}
