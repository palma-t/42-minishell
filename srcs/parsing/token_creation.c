/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_creation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 10:24:06 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:33:42 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"

/*
The function creates a new t_cmd and sets its data
from char *elmt, which is a string cut out from prompt input
*/
t_token	*set_token_data(char *elmt)
{
	t_token	*new;

	new = ft_calloc(1, sizeof(t_token));
	if (!new)
		return (NULL);
	new->content = ft_strdup(elmt);
	if (!new->content)
		return (NULL);
	new->type = identify_type(elmt);
	new->quoted = identify_quote(elmt);
	new->expanded = 0;
	new->removed = 0;
	new->next = NULL;
	return (new);
}

/*
The function cuts out a string from prompt input,
to be passed into one cmd->content.
*/
char	*get_elmt(char *s, int *i)
{
	int		j;
	char	*elmt;
	int		start;
	int		end;

	j = 0;
	start = *i;
	end = get_elmt_len(s, *i);
	if (end == -1)
	{
		printf("error: quote not closed\n");
		return (NULL);
	}
	elmt = ft_calloc(sizeof(char) * (end - start + 2), 1);
	if (!elmt)
		return (NULL);
	while (start <= end)
		elmt[j++] = s[start++];
	elmt[j] = '\0';
	*i = end + 1;
	return (elmt);
}

/*

*/
int	get_elmt_len(char *s, int len)
{
	char	c;

	if (s[len] == '<' || s[len] == '>')
	{
		c = s[len++];
		if (s[len] && s[len] == c)
			len++;
	}
	else if (s[len] != '|')
		len = get_word_len(len, s);
	else
	{
		while (s[len] == '|')
			len++;
	}
	if (len == -1)
		return (len);
	return (len - 1);
}

int	get_word_len(int len, char *s)
{
	char	c;

	while (s[len] && s[len] != ' ' && s[len] != '|'
		&& s[len] != '<' && s[len] != '>')
	{
		if (s[len] == '"' || s[len] == 39)
		{
			c = s[len];
			if (s[len + 1])
				len++;
			else
				return (-1);
			while (s[len] != c)
			{
				len++;
				if (!s[len])
					return (-1);
			}
		}
		len++;
	}
	return (len);
}
