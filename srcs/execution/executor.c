/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 14:27:10 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 13:14:15 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "signals.h"
#include "memory.h"

int			executor(t_cmd *cmd, t_data *data);
static int	execute_pipe(t_cmd *cmd, t_data *data, int old_pfd[2]);
static int	pipe_child(t_cmd *cmd, t_data *data, int old_pfd[2], int pfd[2]);
static int	pipe_parent(t_cmd *cmd, t_data *data, int old_pfd[2], int pfd[2]);

//st_in and st_out are copies of 0 and 1 made at the start of the program and
//not closed till the end
/*
Execute the contents of a t_cmd structure.
Return the status of the executed programmes.
*/
int	executor(t_cmd *cmd, t_data *data)
{
	int	ret;

	data->status = 0;
	data->fdi = dup(data->st_in);
	data->fdo = dup(data->st_out);
	if (data->fdi == -1 || data->fdo == -1 || do_here_docs(cmd, data))
		return (close_here_docs(cmd, data), err1(NULL, 0));
	if (data->status == 130)
	{
		return (close_here_docs(cmd, data),
			close(data->fdi), close(data->fdo), data->status);
	}
	if (cmd->type != PIPE)
		ret = execute_simple(cmd, data);
	else
		ret = execute_pipe(cmd, data, NULL);
	if (dup2(data->fdi, data->st_in) == -1)
		err1(NULL, 0);
	if (dup2(data->fdo, data->st_out) == -1)
		err1(NULL, 0);
	close(data->fdi);
	close(data->fdo);
	data->status = ret;
	close_here_docs(cmd, data);
	return (ret);
}

static int	execute_pipe(t_cmd *cmd, t_data *data, int old_pfd[2])
{
	int	ret;
	int	pfd[2];

	if (cmd == NULL)
		return (1);
	if (cmd->type != CMD)
		pipe(pfd);
	cmd->pid = fork();
	if (cmd->pid == -1)
		return (err1("fork failed\n", 0));
	if (cmd->pid == 0 && cmd->type == CMD)
		pipe_child(cmd, data, old_pfd, NULL);
	else if (cmd->pid == 0 && cmd->type != CMD)
		pipe_child(cmd->left, data, old_pfd, pfd);
	else
		ret = pipe_parent(cmd, data, old_pfd, pfd);
	while (wait(0) != -1)
	{
	}
	return (ret);
}

static int	pipe_child(t_cmd *cmd, t_data *data, int old_pfd[2], int pfd[2])
{
	int	ret;

	if (pfd)
	{
		close(pfd[REND]);
		if (dup2(pfd[WEND], data->st_out) == -1)
			return (err1("dup2 failed\n", 0));
		close(pfd[WEND]);
	}
	if (old_pfd)
	{
		if (dup2(old_pfd[REND], data->st_in) == -1)
			return (err1("dup2 failed\n", 0));
		close(old_pfd[REND]);
	}
	ret = execute_simple(cmd, data);
	safe_exit(cmd, data, ret);
	return (1);
}

static int	pipe_parent(t_cmd *cmd, t_data *data, int old_pfd[2], int pfd[2])
{
	int	ret;

	parent_signals();
	if (old_pfd)
		close(old_pfd[REND]);
	if (cmd->type != CMD)
	{
		close(pfd[WEND]);
		waitpid(cmd->pid, NULL, WNOHANG);
		ret = execute_pipe(cmd->next, data, pfd);
	}
	else
	{
		waitpid(cmd->pid, &ret, 0);
		init_signals();
	}
	return (ret);
}
