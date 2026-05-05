/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 14:37:25 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 12:03:07 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <ctype.h>
# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <string.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <signal.h>
# include <unistd.h>

# include <readline/readline.h>
# include <readline/history.h>

# include "libft.h"
# include "ft_printf.h"

# define REND 0
# define WEND 1

# define MS_PROMPT "minishell$ "
# define HD_PROMPT "heredoc> "

extern int	g_sig;

/*
Struct for env variables
*/
typedef struct s_env
{
	char			*name;
	char			*value;
	struct s_env	*next;
}	t_env;

/*
Contains various data and pointers used throughout the execution of minishell.
*/
typedef struct s_data {
	int				fdi;
	int				fdo;
	int				st_in;
	int				st_out;
	int				status;
	char			**ep;
	t_env			*env_struct;
	char			*cwd;
	char			*input;
	struct s_cmd	*cmd;
}	t_data;

/*
Used to define the type of a t_token and t_cmd structure.
*/
typedef enum e_type
{
	WORD = 0,
	R_IN = 1,
	R_OUT = 2,
	R_HERE = 3,
	R_APP = 4,
	PIPE = 5,
	CMD = 6,
	EMPTY = 7
}	t_type;

/*
Used to define the t_cmd redirections and heredocs
*/
typedef struct s_redir
{
	t_type			type;
	char			**target;
	int				ac;
	int				expand;
	int				fd;
	struct s_redir	*next;
}	t_redir;

/*
Chained list of tokens corresponding to a shell command.
*/
typedef struct s_cmd
{
	t_type			type;
	char			**content;
	int				ac;
	t_redir			*redir;
	struct s_cmd	*left;
	struct s_cmd	*next;
	int				pid;
}	t_cmd;

#endif