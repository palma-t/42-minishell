/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 13:52:24 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:47:11 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "execution.h"

/*
The function iterates over t_cmd *cmd to check
if expansion could be needed anywhere
*/
int	expand(t_token **token, t_data **data)
{
	t_token	*token_tmp;
	t_token	*next;
	t_data	*data_tmp;
	int		ret;

	token_tmp = (*token);
	data_tmp = (*data);
	next = NULL;
	ret = expansion_loop(token, token_tmp, next, data_tmp);
	return (ret);
}

/*
The loop inside expand:
- checks expansion possibility for any token
- checks if an empty token has been created and removes it
- checks if the whole chain is empty
*/
int	expansion_loop(t_token **token, t_token *token_tmp, t_token *next,
	t_data *data_tmp)
{
	while (token_tmp)
	{
		if (token_tmp->type == WORD && ft_strchr(token_tmp->content, '$'))
		{
			if (!check_word_expansion(&token_tmp, data_tmp))
				return (err2("expansion", "allocation error", 0));
			if (token_tmp->left == NULL)
				*token = token_tmp;
			if (ft_strcmp(token_tmp->content, "") == 0 && token_tmp->next)
			{
				next = token_tmp->next;
				replace_empty_var(token, token_tmp);
				token_tmp = next;
				continue ;
			}
			if (!token_tmp->left && !token_tmp->next
				&& is_empty(token_tmp->content))
			{
				(*token)->type = EMPTY;
				return (1);
			}
		}
		token_tmp = token_tmp->next;
	}
	return (1);
}

/*
The function checks if expansion is possible,
depending on quote and heredoc situation
*/
int	check_word_expansion(t_token **token, t_data *data)
{
	if (((*token)->quoted == SINGLE)
		|| ((*token)->left && (*token)->left->type == R_HERE)
		|| (*token)->expanded)
		return (1);
	else
	{
		if (!expand_complex(token, data))
			return (err2("expansion", "allocation error", 0));
	}
	return (1);
}

/*
The function checks if $VAR already exists in 
data->env_struct and can be expanded
*/
char	*expand_var(char *var, t_data *data)
{
	char	*expanded;
	t_env	*tmp;

	tmp = data->env_struct;
	if (ft_strcmp(var, "?") == 0)
		expanded = ft_itoa(data->status);
	else
	{
		while (tmp
			&& var && (ft_strcmp(var, tmp->name) != 0))
			tmp = tmp->next;
		if (tmp)
			expanded = ft_strdup(tmp->value);
		else
			expanded = ft_strdup("");
	}
	free(var);
	if (!expanded)
		return (NULL);
	return (expanded);
}

/*
The function compares two str and
is used to find $VAR inside data->env_struct
to expand the variable
*/
int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	if (s1 == NULL || s2 == NULL)
		return (0);
	while (s1[i] == s2[i] && s1[i] && s2[i])
		i++;
	return (s1[i] - s2[i]);
}
