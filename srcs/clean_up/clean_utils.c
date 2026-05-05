/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 16:56:11 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 15:10:07 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "memory.h"

/*
Free null-terminated char pointer array
*/
void	free_array(char **array)
{
	int	i;

	i = 0;
	if (!array)
		return ;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

void	free_parts(char *before, char *var, char *after)
{
	if (before)
		free(before);
	if (var)
		free(var);
	if (after)
		free(after);
	before = NULL;
	var = NULL;
	after = NULL;
}

char	**free_split(char **str)
{
	int	i;

	i = 0;
	while (str[i] != NULL)
	{
		free(str[i]);
		i++;
	}
	free(str);
	return (NULL);
}
