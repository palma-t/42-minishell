/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_simple.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 10:00:03 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 15:33:17 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "execution.h"
#include "memory.h"

/*
This function iterates over token_content to expand any var inside
while creating a new one (new) with the non-expanded and the expanded
content. It returns this new str.
*/
char	*expand_simple(char *token_content, t_data *data)
{
	char	*var;
	char	*before;
	char	*new;
	char	*tmp;
	int		i;

	i = 0;
	new = NULL;
	while (token_content && token_content[i])
	{
		before = get_before(token_content, &i);
		if (!before)
			return (free(token_content), NULL);
		tmp = join_exp(new, before);
		if (!tmp)
			return (free(token_content), free(before), NULL);
		var = deal_with_var(token_content, &i, data);
		if (!var)
			return (free_parts(token_content, tmp, before), NULL);
		free(new);
		new = join_exp(tmp, var);
		free_parts(tmp, before, var);
	}
	free(token_content);
	return (new);
}

char	*deal_with_var(char *token_content, int *i, t_data *data)
{
	char	*var;

	if (token_content[*i] && is_ok_var(&token_content[*i]))
	{
		(*i)++;
		var = get_var(token_content, *i);
		if (!var)
			return (NULL);
		(*i) = *i + ft_strlen(var);
		var = expand_var(var, data);
	}
	else if (token_content[(*i)])
	{
		var = ft_strdup("$");
		(*i)++;
	}
	else
		var = ft_strdup("");
	if (!var)
		return (NULL);
	return (var);
}

char	*join_exp(char *s1, char *s2)
{
	int		i;
	int		k;
	char	*newstr;

	i = 0;
	k = 0;
	newstr = ft_calloc(ft_strlen(s1) + ft_strlen(s2) + 1, 1);
	if (!newstr)
		return (NULL);
	newstr[0] = '\0';
	while (s1 && s1[i])
	{
		newstr[i] = s1[i];
		i++;
	}
	while (s2 && s2[k])
	{
		newstr[i + k] = s2[k];
		k++;
	}
	newstr[i + k] = '\0';
	return (newstr);
}

char	*get_before(char *token_content, int *i)
{
	char	*before;
	int		len;
	int		j;

	j = 0;
	len = get_before_len(token_content, *i);
	before = malloc(len + 1);
	if (!before)
		return (NULL);
	while (token_content[*i] && token_content[*i] != '$')
		before[j++] = token_content[(*i)++];
	before[j] = '\0';
	return (before);
}

char	*get_var(char *s, int i)
{
	char	*var;
	int		len;
	int		j;

	j = 0;
	len = get_var_len(s, i);
	if (!len)
		return (ft_strdup(""));
	var = ft_calloc(len + 1, sizeof(char));
	if (!var)
		return (NULL);
	while (j < len)
		var[j++] = s[i++];
	var[j] = '\0';
	return (var);
}
