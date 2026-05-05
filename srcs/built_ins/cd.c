/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 17:35:38 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 12:07:55 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "execution.h"
#include "parser.h"

static char	*get_cd_arg(char **args, char *ep[]);

//cd only changes the directory of the current process 
//so if called within a fork it will
//not change the directory of the parent (intended)
//cd should change the value of the PWD environment variable and the OLDPWD
//environment variable

/*
Change the working directory of the current process.
Return 0 on success, >1 on failure.
*/
int	ms_cd(char **args, t_data *data)
{
	const char	*arg = get_cd_arg(args, data->ep);
	char		*cwd;

	if (args && args[0] && args[1] && args[2])
		return (err2("cd", "too many arguments", 1));
	if (arg == NULL)
		return (err2("cd", "HOME not set", 1));
	if (arg[0] == 0)
		return (EXIT_SUCCESS);
	if (chdir(arg) == -1)
		return (err3("cd", arg, NULL, 0));
	data->ep = update_env("OLDPWD", env_content("PWD", data->ep), data->ep);
	cwd = getcwd(NULL, 0);
	data->ep = update_env("PWD", cwd, data->ep);
	free(cwd);
	if (!init_env(&data, data->ep))
		err2("cd", "malloc error", 1);
	return (EXIT_SUCCESS);
}

//If this fails: Error message HOME not set
/*
Return the path of the future directory, given the table of arguments for cd.
Return second argument of the table, if it exists; otherwise, return the home
directory, if it exists; otherwise, return NULL.
*/
static char	*get_cd_arg(char **args, char *ep[])
{
	char	*ret;
	char	**ptr;

	if (args == NULL || args[1] == NULL || args[1][0] == 0)
	{
		ptr = fetch_from_env("HOME", ep);
		if (*ptr == NULL)
			return (NULL);
		ret = *ptr + 5;
		if (*(ret -1) == 0)
			return (NULL);
	}
	else
		ret = args[1];
	return (ret);
}
