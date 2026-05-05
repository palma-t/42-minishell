/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 13:46:53 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/25 13:55:23 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <bsd/string.h>

size_t	ft_strlcat(char *dst, const char *src, size_t siz)
{
	size_t	len_dst;
	size_t	len_src;

	len_dst = ft_strlen(dst);
	len_src = ft_strlen(src);
	if (len_dst >= siz)
		return (siz + len_src);
	if (len_src < siz - len_dst)
		ft_memcpy(dst + len_dst, src, len_src + 1);
	else
	{
		ft_memcpy(dst + len_dst, src, siz - len_dst -1);
		dst[siz -1] = 0;
	}
	return (len_dst + len_src);
}

/* int	main(void)
{
	printf("%zu\n", strlcat("pqrstuvwxyz", "abcd", 6));
	printf("%zu\n", ft_strlcat("pqrstuvwxyz", "abcd", 6));


	char* dst = "pqrstuvwxyz";
	char* src = "abcd";
	printf("%zu    %s\n", strlcat(dst, src, 4), dst);

	char* dst1 = "pqrstuvwxyz";
	char* src1 = "abcd";
	printf("%zu    %s\n", ft_strlcat(dst1, src1, 4), dst1);

	char* dst2 = "aaaaa";
	char* src2 = "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb";
	printf("%zu    %s\n", strlcat(dst2, src2, 0), dst2);

	char* dst3 = "aaaaa";
	char* src3 = "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb";
	printf("%zu    %s\n", ft_strlcat(dst3, src3, 0), dst3);

	char* src4 = "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb";
	char dst4[100] = "aaaaa";
	printf("%zu    %s\n", strlcat(dst4, src4, 100), dst4);

	char dst5[100] = "aaaaa";
	char* src5 = "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb";
	printf("%zu    %s\n", ft_strlcat(dst5, src5, 100), dst5);
	return (0);
} */
