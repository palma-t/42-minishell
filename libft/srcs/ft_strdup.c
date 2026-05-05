/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 15:45:39 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/11 16:45:01 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(char *src)
{
	char	*temp;
	int		i;

	if (src == NULL)
		return (NULL);
	i = 0;
	temp = (char *)malloc(ft_strlen(src) + 1);
	if (temp == 0)
		return (0);
	while (src[i])
	{
		temp[i] = src[i];
		i++;
	}
	temp[i] = 0;
	return (temp);
}

/*
#include <stdio.h>

int	main(int nargs, char* vargs[])
{
	char* new;

	if (nargs == 2)
	{
		new = ft_strdup(vargs[1]);
		printf("%s\n", vargs[1]);
		printf("%s\n", new);
	}
	return (0);
}
*/
