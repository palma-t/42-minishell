/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 13:27:47 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/06/17 16:27:54 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*bag;
	char		*ret;
	ssize_t		br;

	if (BUFFER_SIZE < 1 || fd < 0)
	{
		if (bag)
			free(bag);
		return (NULL);
	}
	ret = NULL;
	ret = fill_ret(bag, ret, fd, &br);
	if (ret == NULL)
		return (NULL);
	if (br < 0)
		return (emergency_exit(&ret, &bag));
	bag = trim(ret);
	if (!bag)
	{
		free(ret);
		return (NULL);
	}
	return (ret);
}

char	*trim(char *ret)
{
	char	*n;
	char	*new;
	int		i;

	i = 0;
	n = ft_strchr(ret, '\n');
	if (*ret == 0)
		return (NULL);
	new = (char *)malloc(ft_strlen(n) + (n == NULL));
	if (new == NULL)
		return (NULL);
	while (n && n[i + 1])
	{
		new[i] = n[i + 1];
		i++;
	}
	new[i] = 0;
	if (n)
		n[1] = 0;
	return (new);
}

char	*fill_ret(char *bag, char *ret, int fd, ssize_t *br)
{
	char	*tmp;

	tmp = (char *)malloc(BUFFER_SIZE + 1);
	if (tmp == NULL)
		return (NULL);
	*br = 1;
	if (!bag)
		bag = ft_strdup("");
	ret = bag;
	while (ret && !ft_strchr(ret, '\n') && *br > 0)
	{
		*br = read(fd, tmp, BUFFER_SIZE);
		if (*br > 0)
		{
			tmp[*br] = 0;
			bag = ret;
			ret = ft_strjoin(bag, tmp);
			free(bag);
		}
	}
	free(tmp);
	return (ret);
}

char	*emergency_exit(char **ret, char **bag)
{
	free(*ret);
	*bag = NULL;
	return (NULL);
}
