/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_write.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 13:04:35 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 13:15:11 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"

int			write_here_doc(int fd, char *line, t_data *data, int expand);
static int	write_var(int fd, char *line, t_data *data, int *i);

int	write_here_doc(int fd, char *line, t_data *data, int expand)
{
	int		i;

	if (line == NULL)
		return (0);
	i = 0;
	while (line[i])
	{
		if (expand && line[i] == '$' && ft_isalnum(line[i + 1]))
			write_var(fd, line, data, &i);
		else
		{
			write(fd, line + i, 1);
			i++;
		}
	}
	write(fd, "\n", 1);
	return (1);
}

static int	write_var(int fd, char *line, t_data *data, int *i)
{
	int		j;
	int		k;
	char	*content;

	j = 1;
	while (ft_isalnum(line [*i + j]))
		j++;
	k = 0;
	while (data->ep[k] && ft_strncmp(line + *i + 1, data->ep[k], j - 1))
		k++;
	content = ft_strchr(data->ep[k], '=');
	if (content)
		content = content + 1;
	*i = *i + j;
	return (write(fd, content, ft_strlen(content)));
}
