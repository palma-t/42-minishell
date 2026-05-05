/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 15:18:31 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/10 14:55:55 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/* char	*ft_strchr(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i] && s[i] != (unsigned char)c)
		i++;
	if (!s[i] && c)
		return (0);
	return ((char *)&s[i]);
} */

char	*ft_strchr(const char *s, int c)
{
	size_t	i;
	size_t	len;

	if (s == NULL)
		return (0);
	i = 0;
	len = ft_strlen(s);
	while (i < len && s[i] != (unsigned char)c)
		i++;
	if (s[i] == (unsigned char)c)
		return ((char *)(s + i));
	return (0);
}

/* int	main(void)
{
	printf("%s\n", ft_strchr("test", '\0'));
	printf("%s\n", strchr("test", '\0'));
	printf("%p\n", ft_strchr("test", '\0'));
	printf("%p\n", strchr("test", '\0'));
	return (0);
} */