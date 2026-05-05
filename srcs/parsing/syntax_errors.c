/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_errors.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 09:19:13 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/05 11:10:02 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "execution.h"

int	syntax_err(const char *msg, char *elmt, int err)
{
	if (err < 1)
		err = errno;
	if (msg == NULL)
		msg = strerror(err);
	write(STDERR_FILENO, "minishell: ", 11);
	write(STDERR_FILENO, msg, ft_strlen(msg));
	write(STDERR_FILENO, " '", 2);
	write(STDERR_FILENO, elmt, ft_strlen(elmt));
	write(STDERR_FILENO, "'", 1);
	write(STDERR_FILENO, "\n", 1);
	return (err);
}
