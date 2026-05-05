/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_quotes2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:07:46 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 14:05:49 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "memory.h"

int	split_token(t_token	*token)
{
	char	**tmp;
	t_token	*new;
	int		i;

	tmp = ft_split(token->content, ' ');
	if (tmp == NULL)
		return (0);
	i = 1;
	free(token->content);
	token->content = tmp[0];
	while (tmp[i] && i++)
	{
		new = ft_calloc(1, sizeof(t_token));
		if (new == NULL)
			return (free_array(tmp), 0);
		new->next = token->next;
		new->left = token;
		new->content = tmp[i -1];
		new->expanded = 1;
		token->next = new;
		token = new;
	}
	free(tmp);
	return (1);
}
