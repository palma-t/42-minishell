/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:04:50 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 09:09:38 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*new;
	size_t	newlen;

	newlen = ft_strlen(s1) + ft_strlen(s2);
	new = (char *)ft_calloc(newlen + 1, 1);
	if (new == NULL)
		return (NULL);
	ft_strlcpy(new, s1, newlen + 1);
	ft_strlcat(new, s2, newlen + 1);
	return (new);
}

/* int	main(void)
{
	char *s1 = "where is my ";
 	char *s2 = "malloc ???";
 
 	char *res = ft_strjoin(s2, s1);
 	if (res == ((void*)0))
 		printf("yay\n");
	printf("nay\n");
	printf("%s\n", res);

	free(res);
	return (0);
} */