/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 13:39:15 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 12:03:44 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "minishell.h"

typedef struct s_cmd	t_cmd;

# define SYN_UNEX "syntax error near unexpected token"
# define ALLOC "allocation error"

typedef enum e_quote
{
	NONE,
	SINGLE,
	DOUBLE,
	INSIDE_SGL,
	INSIDE_DBL,
	MIXT,
	RC
}	t_quote;

typedef struct s_token
{
	char			*content;
	t_type			type;
	t_quote			quoted;
	int				removed;
	int				expanded;
	struct s_token	*left;
	struct s_token	*next;
}	t_token;

//Initialisation
int		init_shell(t_data **data, char **ep);
int		init_env(t_data **data, char **ep);
t_env	*set_new_env(char *ep_env);
size_t	find_length(const char *str, char c);

//Input
char	*take_input(void);
int		is_only_spaces(char *s);
t_cmd	*str_to_cmds(char *s, t_data **data);

//Token creation
t_token	*get_token(char *s);
int		add_token_node(t_token **token, char *elmt, t_token **tmp);
char	*get_elmt(char *s, int *i);
int		get_elmt_len(char *s, int len);
int		get_word_len(int len, char *s);
t_quote	identify_quote(char *s);
t_type	identify_type(char *s);
t_token	*set_token_data(char *elmt);

//Parsing check
int		syntax_err(const char *msg, char *elmt, int err);
int		check_tokens(t_token *token);
int		check_return(t_token *tmp);
int		check_pipe(t_token *tmp);
int		check_redir(t_token *tmp);
int		check_append(t_token *tmp);
int		check_here(t_token *tmp);
int		check_the_rest(t_token *tmp);
t_cmd	*empty_cmd(void);

//Cmd creation
t_cmd	*get_cmds(t_token *token);
t_cmd	*set_new_cmd(t_token **token_tmp);
t_cmd	*get_tree(t_cmd *cmd);
int		add_to_content(t_cmd *cmd, char *word);
int		add_data(t_cmd *new, t_token **token);

//Remove quotes
int		remove_quotes(t_token **token);
int		remove_for_real(t_token *tmp);
char	*remove_both(char *s);
char	*remove_out(char *s);

//Expansion
int		expand(t_token **token, t_data **data);
int		expansion_loop(t_token **token, t_token *token_tmp,
			t_token *next, t_data *data_tmp);
int		check_word_expansion(t_token **token, t_data *data);
char	*expand_var(char *var, t_data *data);
// int		is_quote(char c);
int		ft_strcmp(char *s1, char *s2);
int		is_ok_var(char *s);
void	replace_empty_var(t_token **token, t_token *tmp);
int		is_empty(char *s);

//Simple expansion
char	*expand_simple(char *token_content, t_data *data);
char	*join_exp(char *s1, char *s2);
char	*deal_with_var(char *token_content, int *i, t_data *data);
int		get_var_len(char *s, int i);
int		get_before_len(char *s, int i);
char	*get_before(char *token_content, int *i);
char	*get_var(char *s, int i);

//Complex expansion
int		expand_complex(t_token **token, t_data *data);
int		split_token(t_token	*token);
t_token	*split_quotes(t_token *token, t_data *data);
t_token	*get_tmp_token(char *s, t_token *left);
char	*get_tmp_elmt(char *s, int *i);
int		get_tmp_elmt_len(char *s, int len);
t_token	*zip(t_token *head);

//Get env back to str
int		back_to_str(t_data **data);
int		copy_env(int size, t_data **data);
int		ft_envsize(t_env *lst);

#endif