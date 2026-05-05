/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 13:14:55 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/25 13:46:01 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t siz)
{
	size_t	len_src;

	len_src = ft_strlen(src);
	if (siz > 0)
	{
		if (len_src + 1 < siz)
			ft_memcpy(dst, src, len_src + 1);
		else
		{
			ft_memcpy(dst, src, siz -1);
			dst[siz -1] = 0;
		}
	}
	return (len_src);
}

/* int	main(void)
{
	char	dest[10] = "Smegma";
	printf("%zu \n", strlcpy(dest, "", -1));
	printf("%zu \n", ft_strlcpy(dest, "", -1));

	char*	src = "";
	printf("%zu  %s\n", strlcpy(dest, src, 10), dest);

	char	dest1[10] = "Smegma";
	printf("%zu  %s\n", ft_strlcpy(dest1, src, 10), dest1);

	char	dest2[10] = "Smegma";
	printf("%zu  %s\n", strlcpy(dest2, src, 0), dest2);

	char	dest3[10] = "Smegma";
	printf("%zu  %s\n", ft_strlcpy(dest3, src, 0), dest3);

	char	dest4[10] = "Smegma";
	printf("%zu  %s\n", strlcpy(dest4, "", 0), dest4);

	char	dest5[10] = "Smegma";
	printf("%zu  %s\n", ft_strlcpy(dest5, "", 0), dest5);

	char	dest6[10] = "";
	printf("%zu  %s\n", strlcpy(dest6, src, 0), dest6);

	char	dest7[10] = "";
	printf("%zu  %s\n", ft_strlcpy(dest7, src, 0), dest7);
	return (0);
}
 */