/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 15:56:50 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/28 15:56:54 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	unsigned char	*temp;

	temp = (unsigned char *)s;
	while (n > 0)
	{
		*temp = (unsigned char) '\0';
		temp++;
		n--;
	}
}

/* int main(void)
{
	char	*test;

	test = strdup("testing testing testing");

	printf("%s\n", test);
	ft_bzero(test, 10);
	printf("%s\n", test);
	printf("%c\n", test[11]);
	return (0);
} */