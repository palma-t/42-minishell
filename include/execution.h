/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 16:52:35 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 13:58:51 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include "minishell.h"
# include "get_next_line_bonus.h"

# define STR_ERR_FILE "minishell: %s: %s\n"
# define STR_ERR "minishell: %s\n"

int		executor(t_cmd *cmd, t_data *data);
int		execute_simple(t_cmd *cmd, t_data *data);
int		do_redirections(t_redir *rd, t_data *data);
int		do_here_docs(t_cmd *cmd, t_data *data);

char	*ft_strjoin3(const char *s1, const char *s2, const char *s3);
int		safe_exit(t_cmd *cmd, t_data *data, int status);
void	parent_heredoc(int pid, int *ret, char *tmp);
int		write_here_doc(int fd, char *line, t_data *data, int expand);

int		ms_pwd(char **args, t_data *data);
int		ms_cd(char **args, t_data *data);
int		ms_env(char **s, t_data *data);
int		ms_export(char **s, t_data *data);
int		ms_unset(char **s, t_data *data);
int		ms_echo(char **s, t_data *data);
int		ms_exit(char **args, t_data *data);

char	**fetch_from_env(char *var, char *ep[]);
char	**update_env(char *var, char *content, char *ep[]);
int		table_len(char **table);
char	*env_content(char *var, char *ep[]);

int		err3(const char *prog, const char *name, const char *msg, int err);
int		err2(const char *name, const char *msg, int err);
int		err1(const char *msg, int err);

void	close_here_docs(t_cmd *cmd, t_data *data);

#endif