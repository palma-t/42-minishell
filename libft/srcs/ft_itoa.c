/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:05:21 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/09 10:43:05 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_digits(long int n);
static void	ft_append(char *s, char c);
static void	ft_itoa_r(long int nb, char *num);

static int	ft_digits(long int nb)
{
	if (nb < 0)
		return (1 + ft_digits(-nb));
	if (nb < 10)
		return (1);
	return (1 + ft_digits(nb / 10));
}

static void	ft_append(char *s, char c)
{
	while (*s)
		s++;
	*s = c;
	*(s + 1) = '\0';
}

static void	ft_itoa_r(long int nb, char *num)
{
	if (nb < 0)
	{
		ft_append(num, '-');
		nb = -nb;
	}
	if (nb > 9)
		ft_itoa_r(nb / 10, num);
	ft_append(num, nb % 10 + '0');
}

char	*ft_itoa(int n)
{
	char		*num;
	long int	nb;

	nb = (long int)n;
	num = (char *)malloc(ft_digits(nb) + 1);
	if (num == NULL)
		return (NULL);
	num[0] = '\0';
	ft_itoa_r(nb, num);
	return (num);
}

/* int	main(void)
{
	printf("%d, %s\n", ft_digits(101), ft_itoa(101));
	printf("%d, %s\n", ft_digits(-1), ft_itoa(-1));
	printf("%d, %s\n", ft_digits(0), ft_itoa(0));
	printf("%d, %s\n", ft_digits(-2147483648), ft_itoa(-2147483648));
	printf("%d, %s\n", ft_digits(2147483647), ft_itoa(2147483647));
	return (0);
} */