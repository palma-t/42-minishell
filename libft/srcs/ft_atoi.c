/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 14:44:03 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/25 14:44:05 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_isspace(int c);

static int	ft_isspace(int c)
{
	if (c == 32 || (c > 8 && c < 14))
		return (1);
	else
		return (0);
}

int	ft_atoi(const char *nptr)
{
	int	i;
	int	sign;
	int	value;

	i = 0;
	sign = 1;
	value = 0;
	while (ft_isspace(nptr[i]))
		i++;
	if (nptr[i] == '+' || nptr[i] == '-')
	{
		sign = ((nptr[i] == '+') - (nptr[i] == '-'));
		i++;
	}
	while (ft_isdigit(nptr[i]))
	{
		value = 10 * value + (nptr[i] - '0');
		i++;
	}
	return (sign * value);
}

/* int main(int nargs, char* vargs[])
{
	int i;

	i = 1;
	while (i < nargs)
	{
		printf("atoi:    %d\n", atoi(vargs[i]));
		printf("ft_atoi: %d\n", ft_atoi(vargs[i]));
		i++;
	}
	return (0);
} */