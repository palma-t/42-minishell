/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 10:52:21 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/10 14:53:58 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MEMORY_H
# define MEMORY_H

# include "minishell.h"

typedef struct s_token	t_token;

void	free_env_str(t_data **data);
void	free_env_struct(t_data **data);
void	free_token(t_token *token);
void	free_cmd(t_cmd *cmd);
void	free_cmd_nopipe(t_cmd *cmd);
void	free_cmd_piped(t_cmd *cmd);
void	free_content(char **s, int ac);
void	free_data(t_data **data);
void	free_shell(t_data **data);
void	close_here_docs(t_cmd *cmd, t_data *data);
void	intermediate_free(t_data *data);

void	free_array(char **array);
void	free_parts(char *before, char *var, char *after);
char	**free_split(char **str);

#endif
