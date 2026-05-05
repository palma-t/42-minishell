/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 11:07:29 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/06/17 16:13:08 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static char	*bag[MAX_FD];
	char		*ret;
	ssize_t		br;

	if (BUFFER_SIZE < 1 || fd < 0)
	{
		free_all(bag);
		return (NULL);
	}
	ret = NULL;
	ret = fill_ret(bag, ret, fd, &br);
	if (ret == NULL)
		return (NULL);
	if (br < 0)
		return (emergency_exit(&ret, bag, fd));
	bag[fd] = trim(ret);
	if (!bag[fd])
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

char	*fill_ret(char *bag[], char *ret, int fd, ssize_t *br)
{
	char	*tmp;

	tmp = (char *)malloc(BUFFER_SIZE + 1);
	if (tmp == NULL)
		return (NULL);
	*br = 1;
	if (!bag[fd])
		bag[fd] = ft_strdup("");
	ret = bag[fd];
	while (ret && !ft_strchr(ret, '\n') && *br > 0)
	{
		*br = read(fd, tmp, BUFFER_SIZE);
		if (*br > 0)
		{
			tmp[*br] = 0;
			bag[fd] = ret;
			ret = ft_strjoin(bag[fd], tmp);
			free(bag[fd]);
			bag[fd] = NULL;
		}
	}
	free(tmp);
	return (ret);
}

void	free_all(char *bag[])
{
	int	i;

	i = 0;
	while (i < MAX_FD)
	{
		if (bag[i])
			free(bag[i]);
		i++;
	}
}

char	*emergency_exit(char **ret, char *bag[], int fd)
{
	free(*ret);
	bag[fd] = NULL;
	return (NULL);
}
