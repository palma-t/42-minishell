/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_simple.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 16:22:15 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 13:09:46 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "signals.h"
#include "memory.h"

int			execute_simple(t_cmd *cmd, t_data *data);
static int	do_execve(char *prog, char *progs[], t_data *data);
static int	exec_builtin(char *prog, char *progs[], t_data *data);
static char	*get_command(char *name, char *ep[]);
static int	is_directory(char *name);

/*
Execute a simple command (no operators).
Return the status of the executed programme.
*/
int	execute_simple(t_cmd *cmd, t_data *data)
{
	int		ret;
	char	*prog;
	char	**args;

	if (cmd == NULL)
		return (EXIT_FAILURE);
	ret = do_redirections(cmd->redir, data);
	if (ret)
		return (ret);
	args = cmd->content;
	if (args == NULL || args[0] == NULL || args[0][0] == 0)
		return (EXIT_SUCCESS);
	ret = exec_builtin(args[0], args, data);
	if (ret == -1)
	{
		prog = get_command(args[0], data->ep);
		if (prog == NULL)
			return (err2(args[0], "command not found", 0));
		if (access(prog, X_OK) != 0 || is_directory(prog))
			return (free(prog), err2(args[0], NULL, 0));
		ret = do_execve(prog, args, data);
		free(prog);
	}
	return (ret);
}

/*
This function executes a programme the parameters of which are its inputs.
It creates a fork in order to call execve without exiting the main programme.
*/
static int	do_execve(char *prog, char *progs[], t_data *data)
{
	pid_t	pid;
	int		ret;

	pid = fork();
	if (pid == -1)
		return (err2("do_execve", "fork error", 1));
	if (pid == 0)
	{
		child_signals();
		ret = 0;
		close(data->fdi);
		close(data->fdo);
		close_here_docs(data->cmd, data);
		execve(prog, progs, data->ep);
		free(prog);
		safe_exit(data->cmd, data, 1);
	}
	else
	{
		parent_signals();
		waitpid(pid, &ret, 0);
		print_signals(ret);
		init_signals();
	}
	return (ret);
}

/*
Execute a built-in function.
Return exit status of the function.
*/
static int	exec_builtin(char *prog, char *progs[], t_data *data)
{
	if (ft_strncmp(prog, "echo", 5) == 0)
		return (ms_echo(progs, data));
	else if (ft_strncmp(prog, "cd", 3) == 0)
		return (ms_cd(progs, data));
	else if (ft_strncmp(prog, "pwd", 4) == 0)
		return (ms_pwd(progs, data));
	else if (ft_strncmp(prog, "export", 7) == 0)
		return (ms_export(progs, data));
	else if (ft_strncmp(prog, "unset", 6) == 0)
		return (ms_unset(progs, data));
	else if (ft_strncmp(prog, "env", 4) == 0)
		return (ms_env(progs, data));
	else if (ft_strncmp(prog, "exit", 5) == 0)
		return (ms_exit(progs, data));
	else
		return (-1);
}

/*
Return the path to the executable corresponding to NAME. If NAME is a local
file, return NAME. Otherwise, check the PATH directories for NAME.
Return the path on success, NULL on error.
*/
static char	*get_command(char *name, char *ep[])
{
	char	**path_dirs;
	char	*cmd;
	int		i;

	if (name && ((name[0] == '.' && name[1] == '/') || name[0] == '/'))
		return (ft_strdup(name));
	path_dirs = ft_split(env_content("PATH", ep), ':');
	i = 0;
	while (path_dirs && path_dirs[i])
	{
		cmd = ft_strjoin3(path_dirs[i], "/", name);
		if (cmd == NULL)
			return (free_array(path_dirs), NULL);
		if (!access(cmd, X_OK))
			return (free_array(path_dirs), cmd);
		free(cmd);
		i++;
	}
	free_array(path_dirs);
	return (NULL);
}

static int	is_directory(char *name)
{
	int	fd;
	int	ret;

	ret = 0;
	fd = open(name, O_RDWR);
	if (fd == -1 && errno == EISDIR)
		ret = 1;
	if (fd > -1)
		close(fd);
	return (ret);
}
