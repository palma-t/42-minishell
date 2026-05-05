/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 12:01:22 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:28:12 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "execution.h"
#include "memory.h"

static int	export_none(t_data *data);
static int	export_one(char *arg, t_data *data);
// static char	*export_split(char *content);
//void	create_new_env(t_data *data, char *name, char *new_value);
//int		replace_env(t_data *data, char *name, char *new_value);
//int		get_new_start(char *s);

/*
◦ echo with option -n
◦ cd with only a relative or absolute path
◦ pwd with no options
◦ export with no options
◦ unset with no options
◦ env with no options or arguments
◦ exit with no options
*/

int	ms_export(char **args, t_data *data)
{
	int	i;
	int	status;

	if (args == NULL || args[0] == NULL || args[1] == NULL)
		return (export_none(data));
	i = 1;
	if (args[1][0] == 0)
	{
		err3("export", "''", "not a valid identifier", 1);
		i++;
	}
	status = 0;
	while (args[i])
	{
		status = (status || export_one(args[i], data));
		i++;
	}
	if (!init_env(&data, data->ep))
		err2("export", "malloc error", 1);
	return (status);
}

//length error
static int	export_one(char *arg, t_data *data)
{
	char	*var;
	char	*content;
	int		i;

	if (!arg || !arg[0])
		return (0);
	if (ft_isdigit(arg[0]) || arg[0] == '=')
		return (err3("export", arg, "not a valid identifier", 1));
	i = 0;
	while (arg[i] && arg[i] != '=')
	{
		if (!(ft_isalnum(arg[i]) || arg[i] == '_'))
			return (err3("export", arg, "not a valid identifier", 1));
		i++;
	}
	var = ft_strdup(arg);
	var[i] = 0;
	content = ft_strchr(arg, '=');
	if (content)
		content++;
	data->ep = update_env(var, content, data->ep);
	free(var);
	return (EXIT_SUCCESS);
}

static int	export_none(t_data *data)
{
	int		i;

	i = 0;
	while (data->ep[i])
	{
		printf("declare -x %s\n", data->ep[i]);
		i++;
	}
	return (EXIT_SUCCESS);
}
