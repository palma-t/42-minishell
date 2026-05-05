/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 10:20:19 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:29:57 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "execution.h"

int	is_ok_var(char *s)
{
	int		i;

	i = 0;
	while (s[i] && s[i] != '$')
		i++;
	i++;
	if (!s[i])
		return (0);
	if (s[i] == '?')
		return (1);
	if ((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z')
		|| (s[i] >= '0' && s[i] <= '9') || (s[i] == '_')
		|| (s[i] == '"') || s[i] == 39)
		return (1);
	return (0);
}

void	replace_empty_var(t_token **token, t_token *tmp)
{
	t_token	*left;
	t_token	*next;

	left = tmp->left;
	next = tmp->next;
	if (left)
		left->next = next;
	else
		*token = next;
	if (next)
		next->left = left;
	free(tmp->content);
	free(tmp);
}

void	increment_i(int *i, char quote, char *s)
{
	while (s[(*i)] != quote)
		(*i)++;
}

int	is_empty(char *s)
{
	if (!s || (s && s[0] == '\0'))
		return (1);
	return (0);
}
