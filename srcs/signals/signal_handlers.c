/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_handlers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 14:06:05 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 15:14:43 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "signals.h"

void	print_signals(int ret)
{
	if (WIFSIGNALED(ret))
	{
		if (WTERMSIG(ret) == SIGINT)
			write(1, "\n", 1);
		else if (WTERMSIG(ret) == SIGQUIT)
			write(1, "Quit (core dumped)\n", 20);
	}
}

void	signal_handler(int sig)
{
	g_sig = sig;
	if (sig == SIGINT)
	{
		write (1, "\n", 1);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
	}
}
