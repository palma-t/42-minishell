/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 11:13:47 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/29 11:13:48 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	unsigned char	*temps;

	temps = (unsigned char *)s;
	if (n == 0)
		return (NULL);
	while (n > 1 && *temps != (unsigned char)c)
	{
		temps++;
		n--;
	}
	if (*temps == (unsigned char)c)
		return ((void *)temps);
	else
		return (NULL);
}

/* int main(void)
{
	char *test;

	test = strdup("present them");
	char (s[]) = {1, 2, 3, 4, 5, 0};
	printf("%s\n", (char *)ft_memchr(s, 1, 0));
	printf("%s\n", (char *)memchr(s, 1, 0));
	printf("%s\n", (char *)ft_memchr(test, 0, 0));
	printf("%s\n", (char *)memchr(test, 0, 0));
	printf("%s\n", (char *)ft_memchr(test, '\0', 5));
	printf("%s\n", (char *)memchr(test, '\0', 5));
	printf("%s\n", (char *)ft_memchr(test, '\0', 2));
	printf("%s\n", (char *)memchr(test, '\0', 2));
	return (0);
} */
