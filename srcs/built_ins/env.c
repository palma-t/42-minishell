/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 09:13:06 by pde-told          #+#    #+#             */
/*   Updated: 2026/01/30 17:14:07 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"

int	ms_env(char **args, t_data *data)
{
	int		i;

	(void)args;
	i = 0;
	while (data->ep[i])
	{
		if (ft_strchr(data->ep[i], '='))
			printf("%s\n", data->ep[i]);
		i++;
	}
	return (EXIT_SUCCESS);
}
