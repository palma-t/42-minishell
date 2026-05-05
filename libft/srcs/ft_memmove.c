/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 17:47:46 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/28 17:47:47 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	unsigned char	*tempdest;
	unsigned char	*tempsrc;

	tempdest = (unsigned char *)dest;
	tempsrc = (unsigned char *)src;
	if (!dest && !src)
		return (NULL);
	if (dest - src > 0)
	{
		while (n > 0)
		{
			tempdest[n - 1] = tempsrc[n - 1];
			n--;
		}
	}
	else
	{
		while (n > 0)
		{
			*tempdest++ = *tempsrc++;
			n--;
		}
	}
	return (dest);
}

/* int	main(void)
{
	char	*test1;
	char	*test2;

	ft_memmove(((void*)0), ((void*)0), 5);
	memmove(((void*)0), ((void*)0), 5);

	test1 = strdup("number one piss boy");
	test2 = strdup("number two");
	printf("%s\n", (char *)ft_memmove(test1, test2, 10));
	test1 = strdup("number one piss boy");
	test2 = strdup("number two");
	printf("%s\n", (char *)memmove(test1, test2, 10));
	test1 = strdup("number one piss boy");
	test2 = test1 + 3;
	printf("%s\n", (char *)ft_memmove(test1, test2, 4));
	test1 = strdup("number one piss boy");
	test2 = test1 + 3;
	printf("%s\n", (char *)memmove(test1, test2, 4));
	test1 = strdup("number one piss boy");
	test2 = test1 + 3;
	printf("%s\n", (char *)ft_memmove(test2, test1, 4));
	test1 = strdup("number one piss boy");
	test2 = test1 + 3;
	printf("%s\n", (char *)memmove(test2, test1, 4));
	return (0);
} */