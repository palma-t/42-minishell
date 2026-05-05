/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 17:44:41 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/28 17:44:42 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	unsigned char	*tempdest;
	unsigned char	*tempsrc;

	if (!dest && !src)
		return (NULL);
	tempdest = (unsigned char *)dest;
	tempsrc = (unsigned char *)src;
	while (n > 0)
	{
		*tempdest++ = *tempsrc++;
		n--;
	}
	return (dest);
}

/* int	main(void)
{
	ft_memcpy(((void*)0), ((void*)0), 3);
	memcpy(((void*)0), ((void*)0), 3);
	return (0);
} */