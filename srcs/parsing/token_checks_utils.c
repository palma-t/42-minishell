/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_checks_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 09:41:45 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:58:31 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "memory.h"

int	check_pipe(t_token *tmp)
{
	t_token	*temp;

	temp = tmp;
	while (temp)
	{
		if ((temp->type == PIPE && !temp->next)
			|| (temp->type == PIPE && !temp->left)
			|| (temp->type == PIPE && temp->next->type == PIPE)
			|| (temp->type == PIPE && temp->left->type != WORD))
			return (syntax_err(SYN_UNEX, "|", 0));
		if (((ft_strncmp(temp->content, "||", 2) == 0) && !temp->left)
			|| (ft_strncmp(temp->content, "||", 2) == 0
				&& temp->left->type != WORD))
			return (syntax_err(SYN_UNEX, "||", 0));
		if (ft_strlen(temp->content) >= 3 && temp->content[1] == '|'
			&& temp->content[2] == '|')
			return (syntax_err(SYN_UNEX, "||", 0));
		temp = temp->next;
	}
	return (1);
}

int	check_redir(t_token *tmp)
{
	if (tmp->type == R_IN && !tmp->next)
		return (syntax_err(SYN_UNEX, "newline", 0));
	if (tmp->type == R_IN && tmp->next->type != WORD)
		return (syntax_err(SYN_UNEX, tmp->content, 0));
	if (tmp->type == R_OUT && !tmp->next)
		return (syntax_err(SYN_UNEX, "newline", 0));
	if (tmp->type == R_OUT && tmp->next->type != WORD)
		return (syntax_err(SYN_UNEX, tmp->content, 0));
	return (1);
}

int	check_append(t_token *tmp)
{
	if (tmp->type == R_APP && !tmp->next)
		return (syntax_err(SYN_UNEX, "newline", 0));
	if (tmp->type == R_APP && (tmp->next->type == R_IN
			|| tmp->next->type == R_OUT))
		return (syntax_err(SYN_UNEX, tmp->next->content, 0));
	if (tmp->type == R_APP && tmp->next->type != WORD)
		return (syntax_err(SYN_UNEX, ">>", 0));
	return (1);
}

int	check_here(t_token *tmp)
{
	if (tmp->type == R_HERE && !tmp->next)
		return (syntax_err(SYN_UNEX, "newline", 0));
	if (tmp->type == R_HERE && tmp->left
		&& (tmp->left->type != WORD || tmp->next->type != WORD))
		return (syntax_err(SYN_UNEX, "<<", 0));
	return (1);
}

int	check_the_rest(t_token *tmp)
{
	if ((ft_strncmp(tmp->content, "&&", 2) == 0) && !tmp->next)
		return (syntax_err(SYN_UNEX, "&&", 0));
	return (1);
}
