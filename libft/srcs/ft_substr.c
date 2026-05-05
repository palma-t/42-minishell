/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:04:40 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/29 13:04:41 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*sstr;
	size_t	i;
	size_t	rlen;

	i = 0;
	if (start < ft_strlen(s))
		rlen = ft_strlen(s + start);
	else
		rlen = 0;
	if (len < rlen)
		rlen = len;
	sstr = (char *)ft_calloc(rlen + 1, 1);
	if (sstr == NULL)
		return (NULL);
	if (start < ft_strlen(s))
	{
		while (i < len && *(s + start + i))
		{
			*(sstr + i) = *(s + start + i);
			i++;
		}
	}
	return (sstr);
}
