/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 17:22:21 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 12:09:54 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

//tested, should work
//Je garde args dans le prototypage par amour de la symmetrie
/*
Print the current working directory to the output.
Return 0 on success, 1 on failure.
*/
int	ms_pwd(char **args, t_data *data)
{
	char	*cwd;

	(void)args;
	cwd = getcwd(NULL, 0);
	if (write(data->st_out, cwd, ft_strlen(cwd)) == -1)
		return (EXIT_FAILURE);
	if (write(data->st_out, "\n", 1) == -1)
		return (EXIT_FAILURE);
	free(cwd);
	return (EXIT_SUCCESS);
}
