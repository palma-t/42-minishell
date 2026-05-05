/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tolower.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 16:46:39 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/29 16:46:41 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_tolower(int c)
{
	if (c < 'A' || c > 'Z')
		return (c);
	return (c + 32);
}

/* int	main(void)
{
	printf("%d\n", tolower('A'));
	printf("%d\n", ft_tolower('A'));

	printf("%d\n", tolower('0'));
	printf("%d\n", ft_tolower('0'));

	printf("%d\n", tolower('b'));
	printf("%d\n", ft_tolower('b'));

	printf("%d\n", tolower(112));
	printf("%d\n", ft_tolower(112));
	return (0);
}
 */