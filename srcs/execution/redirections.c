/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 16:49:33 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 13:08:51 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int			do_redirections(t_redir *rd, t_data *data);
static int	redirect_in(t_redir *rd, t_data *data);
static int	redirect_out(t_redir *rd, t_data *data);
static int	redirect_heredoc(t_redir *rd, t_data *data);
static int	redirect_append(t_redir *rd, t_data *data);

/*
Read through a t_redir structure, assuming it is linear, and create all the
redirections specified within.
The function fails if any of the redirections produces an error.
Return 0 on success, error status on failure.
*/
int	do_redirections(t_redir *rd, t_data *data)
{
	int		status;
	t_redir	*read;

	status = EXIT_SUCCESS;
	read = rd;
	while (read)
	{
		if (read->type == R_IN)
			status = redirect_in(read, data);
		else if (read->type == R_OUT)
			status = redirect_out(read, data);
		else if (read->type == R_HERE)
			status = redirect_heredoc(read, data);
		else if (read->type == R_APP)
			status = redirect_append(read, data);
		if (status != EXIT_SUCCESS)
			break ;
		read = read->next;
	}
	return (status);
}

//do empty pipe thing if error?
/*
Redirect input (<).
The function expands the string argument and checks for word splitting.
Return 1 on success, error status on failure.
*/
static int	redirect_in(t_redir *rd, t_data *data)
{
	int		fd;

	if (rd->ac != 1)
		return (err2(rd->target[0], "ambiguous redirect", 1));
	fd = open(rd->target[0], O_RDONLY);
	if (fd < 0)
		return (err2(rd->target[0], NULL, 0));
	if (dup2(fd, data->st_in) == -1)
		return (err1(NULL, 0));
	close(fd);
	return (EXIT_SUCCESS);
}

//O_WRONLY | O_TRUNC | O_CREAT | __O_CLOEXEC = 02001101
/*
Redirect output (>).
The function expands the string argument and checks for word splitting.
Return 0 on success, error status on failure.
*/
static int	redirect_out(t_redir *rd, t_data *data)
{
	int		fd;

	if (rd == NULL)
		return (EXIT_SUCCESS);
	if (rd->ac != 1)
		return (err2(rd->target[0], "ambiguous redirect", 1));
	fd = open(rd->target[0], 02001101, 0777);
	if (fd < 0)
		return (err2(rd->target[0], NULL, 0));
	if (dup2(fd, data->st_out) == -1)
		return (err1(NULL, 0));
	close(fd);
	return (EXIT_SUCCESS);
}

/*
Redirect input to a here-document (<<).
Return 0 on success, error status on failure.
*/
static int	redirect_heredoc(t_redir *rd, t_data *data)
{
	int	fd;

	fd = rd->fd;
	if (fd == -1)
		return (EXIT_FAILURE);
	if (dup2(fd, data->st_in) == -1)
		return (err1(NULL, 0));
	close(fd);
	rd->fd = -1;
	return (EXIT_SUCCESS);
}

//O_WRONLY | O_APPEND | O_CREAT | __O_CLOEXEC = 02002101
/*
This function redirects and appends output (>>).
The argument is first expanded; word splitting is checked.
Return 0 on success, error status on failure.
*/
static int	redirect_append(t_redir *rd, t_data *data)
{
	int		fd;

	if (rd->ac != 1)
		return (err2(rd->target[0], "ambiguous redirect", 1));
	fd = open(rd->target[0], 02002101, 0777);
	if (fd < 0)
		return (err2(rd->target[0], NULL, 0));
	if (dup2(fd, data->st_out) == -1)
		return (err1(NULL, 0));
	close(fd);
	return (EXIT_SUCCESS);
}
