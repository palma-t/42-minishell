/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_complex.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 10:01:05 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:25:56 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "execution.h"
#include "memory.h"

int	expand_complex(t_token **token, t_data *data)
{
	t_token	*read;
	t_token	*next;
	t_token	*tmp;

	read = *token;
	next = read->next;
	tmp = split_quotes(read, data);
	if (!tmp)
		return (err2("expansion", ALLOC, 0));
	free(read->content);
	free(read);
	read = zip(tmp);
	if (!read)
		return (free_token(tmp), free_token(next), err2("expansion", ALLOC, 0));
	*token = read;
	if (next)
	{
		while (read->next)
			read = read->next;
		read->next = next;
		next->left = read;
	}
	return (1);
}
