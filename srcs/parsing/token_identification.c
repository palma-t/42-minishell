/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_identification.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 10:24:15 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/06 15:48:02 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"

/*
The function identifies the type of cmd->content.
*/
t_type	identify_type(char *s)
{
	if (s[0] == '<' && s[1] == '<')
		return (R_HERE);
	if (s[0] == '>' && s[1] == '>')
		return (R_APP);
	if (s[0] == '<' && !s[1])
		return (R_IN);
	if (s[0] == '>' && !s[1])
		return (R_OUT);
	if (s[0] == '|' && !s[1])
		return (PIPE);
	return (WORD);
}

static void	get_sgl_dbl(int *sgl, int *dbl, char *s)
{
	int		i;
	char	quote;

	i = 0;
	while (s[i])
	{
		if (s[i] == '"' || s[i] == 39)
		{
			quote = s[i];
			if (s[i] == '"')
				(*dbl) += 2;
			else
				(*sgl) += 2;
			i++;
			while (s[i] != quote)
				i++;
		}
		i++;
	}
}

/*
The function identifies if token->content is quoted or not, and how.
We have already checked that they worked as pairs in get_elmt_len.
SINGLE = ext, aucun a l'interieur
DOUBLE = ext, aucun a l'interieur
INSIDE_DBL = could be inside and out. but only double
INSIDE_SGL = could be inside and out, but only single
MIXT = a mixt of both
*/
t_quote	identify_quote(char *s)
{
	int		len;
	int		sgl;
	int		dbl;

	sgl = 0;
	dbl = 0;
	len = ft_strlen(s);
	get_sgl_dbl(&sgl, &dbl, s);
	if (dbl == 2 && (s[0] == '"' && s[len - 1] == '"'))
		return (DOUBLE);
	else if (dbl && !sgl)
		return (INSIDE_DBL);
	else if (sgl == 2 && (s[0] == 39 && s[len - 1] == 39))
		return (SINGLE);
	else if (sgl && !dbl)
		return (INSIDE_SGL);
	else if (dbl && sgl)
		return (MIXT);
	return (NONE);
}
