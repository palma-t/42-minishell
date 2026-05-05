/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 10:29:22 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/06 15:52:36 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "memory.h"

/*
The function takes input from prompt, adds it to history
and gets it inside *s (*input in main). If empty prompt
or allocation failed, it returns NULL.
*/
char	*take_input(void)
{
	char	*buf;
	char	*s;

	buf = readline(MS_PROMPT);
	if (buf)
	{
		if (*buf)
			add_history(buf);
		s = ft_strdup(buf);
		free(buf);
		if (!s)
			return (NULL);
		return (s);
	}
	else
	{
		printf("exit\n");
		return (NULL);
	}
}

int	is_only_spaces(char *s)
{
	int		i;

	i = 0;
	while (s[i])
	{
		if (s[i] != ' ' && s[i] != '\t')
			return (0);
		i++;
	}
	return (1);
}
