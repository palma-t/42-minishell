/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 14:27:08 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 15:36:07 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "execution.h"
#include "parser.h"
#include "signals.h"
#include "memory.h"

int		g_sig = 0;

void	parse_input(t_data *data)
{
	data->input = take_input();
	if (!data->input)
	{
		free_shell(&data);
		exit(EXIT_SUCCESS);
	}
	if (g_sig > 0)
	{
		data->status = 128 + g_sig;
		g_sig = 0;
	}
	if (data->input[0] == '\0' || is_only_spaces(data->input))
	{
		if (data->input)
			free(data->input);
		data->input = NULL;
		data->cmd = ft_calloc(1, sizeof(t_cmd));
		if (data->cmd)
			data->cmd->type = EMPTY;
	}
	else
		data->cmd = str_to_cmds(data->input, &data);
}

int	main(int ac, char *av[], char *ep[])
{
	t_data	*data;

	(void)ac;
	(void)av;
	if (!init_shell(&data, ep))
		return (free_shell(&data), 1);
	while (1)
	{
		parse_input(data);
		if (!data->cmd)
			return (rl_clear_history(), free_shell(&data), 1);
		if (data->cmd->type != EMPTY)
			executor(data->cmd, data);
		intermediate_free(data);
	}
	free_shell(&data);
	return (EXIT_SUCCESS);
}
