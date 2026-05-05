/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 15:18:38 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/28 15:18:47 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int	i;

	i = ft_strlen(s);
	while (i > 0 && s[i] != (unsigned char)c)
		i--;
	if (i == 0 && s[0] != (unsigned char)c)
		return (NULL);
	return ((char *)&s[i]);
}

/* int	main(void)
{
	printf("%s\n", ft_strrchr("king of smegma", 'b'));
	printf("%s\n", ft_strrchr("king of smegma", 'g'));
	printf("%s\n", ft_strrchr("king of smegma", 'a'));
	printf("%s\n", ft_strrchr("king of smegma", 'k'));
	return (0);
} */
