/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zip.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 17:33:52 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 13:34:15 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "memory.h"

static void	merge(t_token *t1, t_token *t2);

/*
Takes the head of a token chain that has already been submitted to variable and
word expansion. Joins up the tokens where appropriate.
*/
t_token	*zip(t_token *head)
{
	t_token	*tmp;

	tmp = head;
	if (!tmp)
		return (NULL);
	while (tmp && tmp->next)
	{
		if (!(tmp->quoted == NONE && tmp->next->quoted == NONE))
		{
			merge(tmp, tmp->next);
			if (tmp->content == NULL)
				return (free_token(head), NULL);
		}
		else
			tmp = tmp->next;
	}
	return (head);
}

static void	merge(t_token *t1, t_token *t2)
{
	char	*tmp;

	tmp = ft_strjoin(t1->content, t2->content);
	free(t1->content);
	free(t2->content);
	t1->content = tmp;
	t1->type = t2->type;
	t1->quoted = t2->quoted;
	t1->removed = t2->removed;
	t1->next = t2->next;
	free(t2);
}
