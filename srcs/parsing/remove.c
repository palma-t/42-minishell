/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 09:59:51 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:32:22 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "execution.h"

/*
The function removes external quotes from any cmd->content
that may contain them. Doesn't check missing quotes, done before
*/
int	remove_quotes(t_token **token)
{
	t_token	*tmp;

	tmp = (*token);
	while (tmp)
	{
		if (tmp->quoted == DOUBLE || tmp->quoted == SINGLE
			|| tmp->quoted == INSIDE_SGL
			|| tmp->quoted == INSIDE_DBL
			|| tmp->quoted == MIXT)
		{
			if (!tmp->removed)
			{
				if (!remove_for_real(tmp))
					return (0);
			}
		}
		tmp = tmp->next;
	}
	return (1);
}

int	remove_for_real(t_token *tmp)
{
	char	*without_quotes;

	if (tmp->quoted == DOUBLE || tmp->quoted == SINGLE)
		without_quotes = remove_out(tmp->content);
	else
		without_quotes = remove_both(tmp->content);
	if (!without_quotes)
		return (err2("quote removal", "allocation error", 0));
	free(tmp->content);
	tmp->content = ft_strdup(without_quotes);
	free(without_quotes);
	if (!tmp->content)
		return (err2("quote removal", "allocation error", 0));
	tmp->removed = 1;
	return (1);
}

static int	count_both(char *s)
{
	int		count;
	int		i;
	char	quote;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] == '"' || s[i] == 39)
		{
			count++;
			quote = s[i];
			i++;
			while (s[i] != quote)
				i++;
		}
		i++;
	}
	return (count);
}

/*
This functions removes all needed quotes,
whatever the type
*/
char	*remove_both(char *s)
{
	char	*without;
	char	quote;
	int		i;
	int		j;

	i = 0;
	j = 0;
	without = ft_calloc(ft_strlen(s) - (count_both(s) * 2) + 1, 1);
	if (!without)
		return (NULL);
	while (s[i])
	{
		while (s[i] && s[i] != '"' && s[i] != 39)
			without[j++] = s[i++];
		if (s[i] == '"' || s[i] == 39)
		{
			quote = s[i++];
			while (s[i] != quote)
				without[j++] = s[i++];
		}
		if (s[i] == quote)
			i++;
	}
	without[j] = '\0';
	return (without);
}

/*
This functions removes quotes
when they're only at beginning and end of s
*/
char	*remove_out(char *s)
{
	char	*without;
	int		len;
	int		i;

	i = 0;
	len = ft_strlen(s);
	without = ft_calloc(len - 1, 1);
	if (!without)
		return (NULL);
	while (i < len - 2)
	{
		without[i] = s[i + 1];
		i++;
	}
	without[i] = '\0';
	return (without);
}
