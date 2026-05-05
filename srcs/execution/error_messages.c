/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_messages.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 13:57:22 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 13:09:25 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "execution.h"

int	err3(const char *prog, const char *name, const char *msg, int err);
int	err2(const char *name, const char *msg, int err);
int	err1(const char *msg, int err);

int	err3(const char *prog, const char *name, const char *msg, int err)
{
	if (err < 1)
		err = errno;
	if (msg == NULL)
		msg = strerror(err);
	write(STDERR_FILENO, "minishell: ", 11);
	write(STDERR_FILENO, prog, ft_strlen(prog));
	write(STDERR_FILENO, ": ", 2);
	write(STDERR_FILENO, name, ft_strlen(name));
	write(STDERR_FILENO, ": ", 2);
	write(STDERR_FILENO, msg, ft_strlen(msg));
	write(STDERR_FILENO, "\n", 1);
	return (err);
}

int	err2(const char *name, const char *msg, int err)
{
	if (err < 1)
		err = errno;
	if (msg == NULL)
		msg = strerror(err);
	write(STDERR_FILENO, "minishell: ", 11);
	write(STDERR_FILENO, name, ft_strlen(name));
	write(STDERR_FILENO, ": ", 2);
	write(STDERR_FILENO, msg, ft_strlen(msg));
	write(STDERR_FILENO, "\n", 1);
	return (err);
}

int	err1(const char *msg, int err)
{
	if (err < 1)
		err = errno;
	if (msg == NULL)
		msg = strerror(err);
	write(STDERR_FILENO, "minishell: ", 11);
	write(STDERR_FILENO, ": ", 2);
	write(STDERR_FILENO, msg, ft_strlen(msg));
	write(STDERR_FILENO, "\n", 1);
	return (err);
}
