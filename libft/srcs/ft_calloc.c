/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 11:46:09 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/29 11:46:16 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	unsigned char	*temp;

	if (size == 0 || nmemb == 0)
	{
		temp = malloc(0);
		return (temp);
	}
	if (2147483647 / size < nmemb)
		return (NULL);
	temp = (unsigned char *)malloc(size * nmemb);
	if (temp == NULL)
		return (NULL);
	ft_bzero(temp, size * nmemb);
	return ((void *)temp);
}
