/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_checks.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 15:38:23 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:33:17 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "memory.h"

int	check_empty(t_token *tmp)
{
	if (tmp->type == EMPTY)
		return (0);
	return (1);
}

int	check_return(t_token *tmp)
{
	if (!check_empty(tmp))
		return (0);
	if (!check_pipe(tmp))
		return (0);
	if (!check_append(tmp))
		return (0);
	if (!check_here(tmp))
		return (0);
	if (!check_redir(tmp))
		return (0);
	if (!check_the_rest(tmp))
		return (0);
	return (1);
}

int	check_tokens(t_token *token)
{
	t_token	*tmp;
	int		ret;

	tmp = token;
	ret = 1;
	while (tmp)
	{
		ret = check_return(tmp);
		if (ret != 1)
			return (ret);
		else
			tmp = tmp->next;
	}
	return (ret);
}

t_cmd	*empty_cmd(void)
{
	t_cmd	*empty;

	empty = ft_calloc(sizeof(t_cmd), 1);
	if (!empty)
		return (NULL);
	empty->type = EMPTY;
	empty->content = NULL;
	empty->redir = NULL;
	empty->left = NULL;
	empty->next = NULL;
	return (empty);
}
