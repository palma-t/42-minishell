/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 16:52:11 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 15:44:06 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "memory.h"
#include "signals.h"

int			do_here_docs(t_cmd *cmd, t_data *data);
static int	here_doc(char *limiter, t_data *data, int expand);
static int	parent_here_doc(int pid, int *ret);
static void	child_here_doc(char *lim, int pipefd[2], t_data *data, int expand);
static void	child_exit(char *lim, int pipefd[2], t_data *data);

/*
Iterate through a chained list of redirections and open all the here-documents.
Stash the file descriptors for later redirection.
Return 0 on success, 1 on failure.
*/
int	do_here_docs(t_cmd *cmd, t_data *data)
{
	t_redir	*read;
	int		ret;

	if (!cmd)
		return (EXIT_SUCCESS);
	if (cmd->type == PIPE)
		ret = (do_here_docs(cmd->left, data) || do_here_docs(cmd->next, data));
	else if (cmd->type == WORD || cmd->type == CMD)
	{
		read = cmd->redir;
		while (read)
		{
			if (read->type == R_HERE)
			{
				read->fd = here_doc(read->target[0], data, read->expand);
				if (read->fd == -1)
					return (EXIT_FAILURE);
				if (read->fd == -2)
					return (EXIT_SUCCESS);
			}
			read = read->next;
		}
	}
	return (EXIT_SUCCESS);
}

/*
Create a here-document. Provided a limiter string, the function will read
from standard input until one of the lines matches the limiter string. The
bytes read from the standard input are written to a new file descriptor using a
pipe; this file descriptor is the output of the function.
Returns a file descriptor if succcessful, -1 if not.
*/
static int	here_doc(char *limiter, t_data *data, int expand)
{
	int		pipefd[2];
	int		pid;

	if (pipe(pipefd) == -1)
		return (err2("here document", NULL, 0), -1);
	pid = fork();
	if (pid == -1)
		return (err2("here document", NULL, 0), -1);
	if (pid == 0)
		child_here_doc(limiter, pipefd, data, expand);
	else
		data->status = parent_here_doc(pid, pipefd);
	if (data->status == 130)
		return (close(pipefd[REND]), -2);
	return (pipefd[REND]);
}

static void	child_here_doc(char *lim, int pipefd[2], t_data *data, int expand)
{
	char	*line;

	heredoc_signals();
	line = readline(HD_PROMPT);
	if (g_sig > 0)
		child_exit(lim, pipefd, data);
	while (line)
	{
		if (ft_strncmp(line, lim, ft_strlen(lim) + 1) == 0)
			break ;
		write_here_doc(pipefd[WEND], line, data, expand);
		free(line);
		line = readline(HD_PROMPT);
		if (g_sig > 0)
			child_exit(lim, pipefd, data);
	}
	free(line);
	close(pipefd[WEND]);
	close(pipefd[REND]);
	safe_exit(data->cmd, data, 0);
}

static int	parent_here_doc(int pid, int pipefd[2])
{
	int	ret;

	(void)pipefd;
	close(pipefd[WEND]);
	parent_signals();
	waitpid(pid, &ret, 0);
	print_signals(ret / 256);
	init_signals();
	return (ret / 256);
}

static void	child_exit(char *lim, int pipefd[2], t_data *data)
{
	free(lim);
	close(pipefd[WEND]);
	close(pipefd[REND]);
	g_sig = 0;
	safe_exit(data->cmd, data, 130);
}
