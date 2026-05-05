/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_heredoc.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 12:38:55 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/13 12:43:08 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	close_here_docs(t_cmd *cmd, t_data *data)
{
	t_redir	*read;

	if (cmd)
	{
		if (cmd->type == PIPE)
		{
			close_here_docs(cmd->left, data);
			close_here_docs(cmd->next, data);
		}
		else if (cmd->type == WORD || cmd->type == CMD)
		{
			read = cmd->redir;
			while (read)
			{
				if (read->type == R_HERE && read->fd > 0)
					close(read->fd);
				read = read->next;
			}
		}
	}
}
