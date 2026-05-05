/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_len.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 14:38:48 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:26:01 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "execution.h"

/*
The 3 next functions get the length of the 3 splitted
elements of token_content in expand_simple().
They are called in get_before(), get_var() and get_after()
*/
int	get_var_len(char *s, int i)
{
	int		j;

	j = 0;
	if (s[i] >= '0' && s[i] <= '9')
		return (1);
	if (s[i] == '?')
		return (1);
	while (s[j + i] && ((s[j + i] == '_')
			|| (s[j + i] >= 'a' && s[j + i] <= 'z')
			|| (s[j + i] >= 'A' && s[j + i] <= 'Z')
			|| (s[j + i] >= '0' && s[j + i] <= '9')))
		j++;
	return (j);
}

int	get_before_len(char *s, int i)
{
	if (!s[i])
		return (0);
	while (s[i] && s[i] != '$')
		i++;
	return (i);
}
