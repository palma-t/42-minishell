/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:05:01 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/29 13:05:02 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strtrim(char const *s1, char const *set)
{
	char	*trimmed;
	int		start;
	int		end;
	int		i;

	start = 0;
	end = ft_strlen(s1);
	i = 0;
	while (s1[start] && ft_strchr(set, (int)s1[start]))
		start++;
	if (s1[start])
	{
		while (ft_strchr(set, (int)s1[end -1]))
			end--;
	}
	trimmed = (char *)ft_calloc(end - start + 1, 1);
	if (trimmed == NULL)
		return (NULL);
	while (start < end)
	{
		trimmed[i] = s1[start];
		i++;
		start++;
	}
	return (trimmed);
}

/* int	main(void)
{
	char *(str1) = " ,,, ,   ++=,, A thousand thousand slimy things,,, + ++ ,, += ";
	char *(lims) = " ,=+";
	
	printf("%s\n", ft_strtrim(lims, lims));
	printf("%s\n", ft_strtrim(str1, lims));
	return (0);
} */