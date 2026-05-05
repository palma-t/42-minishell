/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 16:07:11 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/05/05 10:49:06 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "execution.h"

char		**fetch_from_env(char *var, char *ep[]);
char		**update_env(char *var, char *content, char *ep[]);
static char	**insert_new_var_in_ep(char *var, char *content, char *ep[]);
int			table_len(char **table);
char		*env_content(char *var, char *ep[]);

//Needs to use = in the comparison
/*
Return a pointer to the requested environment variable within the environment
table, or NULL.
*/
char	**fetch_from_env(char *var, char *ep[])
{
	int	i;
	int	len;

	i = 0;
	len = ft_strlen(var);
	if (ep == NULL)
		return (NULL);
	while (ep[i] && !(ft_strncmp(var, ep[i], len) == 0
			&& (ep[i][len] == 0 || ep[i][len] == '=')))
		i++;
	return (ep + i);
}

char	*env_content(char *var, char *ep[])
{
	char	*content;
	char	**pin;

	pin = fetch_from_env(var, ep);
	if (*pin == NULL)
		return (NULL);
	content = ft_strchr(*pin, '=');
	if (content == NULL || content + 1 == NULL)
		return (NULL);
	return (content + 1);
}

/*
Change the environment variable VAR to the value content, or add
the variable VAR to the environment table.
Return environment table pointer, or NULL on error.
*/
char	**update_env(char *var, char *content, char *ep[])
{
	char	**read;

	read = fetch_from_env(var, ep);
	if (*read)
	{
		if (content)
		{
			free(*read);
			*read = ft_strjoin3(var, "=", content);
			if (read == NULL)
				err2("update_env", NULL, 0);
		}
		return (ep);
	}
	else
		return (insert_new_var_in_ep(var, content, ep));
}

static char	**insert_new_var_in_ep(char *var, char *content, char *ep[])
{
	char	**ret;
	int		i;

	ret = (char **)ft_calloc(table_len(ep) + 2, sizeof(char *));
	i = 0;
	while (ep[i])
	{
		ret[i] = ep[i];
		i++;
	}
	if (content)
		ret[i] = ft_strjoin3(var, "=", content);
	else
		ret[i] = ft_strdup(var);
	free(ep);
	return (ret);
}

/*
Return the length of a null-terminated table of characters.
*/
int	table_len(char **table)
{
	int	i;

	i = 0;
	if (table == NULL)
		return (0);
	while (table[i])
		i++;
	return (i);
}
