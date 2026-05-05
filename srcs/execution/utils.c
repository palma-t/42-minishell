/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 17:06:11 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 13:12:34 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "memory.h"
#include "signals.h"

/*
Concatenate three strings
*/
char	*ft_strjoin3(const char *s1, const char *s2, const char *s3)
{
	char	*tmp;
	char	*ret;

	tmp = ft_strjoin(s1, s2);
	if (tmp == NULL)
		return (NULL);
	ret = ft_strjoin (tmp, s3);
	free(tmp);
	return (ret);
}

//If redefining this function I would remove cmd from the parameters
//also this function actually returns nothing
/*
Free all memory that has been allocated on the heap and all open file
descriptors at the execution stage.
*/
int	safe_exit(t_cmd *cmd, t_data *data, int status)
{
	(void)cmd;
	close_here_docs(data->cmd, data);
	close(data->fdi);
	close(data->fdo);
	free_shell(&data);
	exit(status);
}
