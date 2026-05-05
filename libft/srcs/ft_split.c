/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:05:12 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/09 13:12:03 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_wordcount(char const *s, char c);
static int	ft_lenword(char const *s, char c, int i);
static char	*ft_nextword(char const *s, char c, int *i, int next);
static void	ft_free_all(char **table, int size);

static int	ft_wordcount(char const *s, char c)
{
	int	i;

	i = 0;
	while (s[i] == c)
		i++;
	if (!s[i])
		return (0);
	while (s[i] && s[i] != c)
		i++;
	if (s[i])
		return (1 + ft_wordcount(s + i, c));
	else
		return (1);
}

static int	ft_lenword(char const *s, char c, int i)
{
	int	len;

	len = 0;
	while (s[i] == c)
		i++;
	if (!s[i])
		return (0);
	while (s[i + len] && s[i + len] != c)
		len++;
	return (len);
}

static char	*ft_nextword(char const *s, char c, int *i, int next)
{
	char	*word;
	int		j;

	j = 0;
	word = (char *)malloc(next + 1);
	if (word == NULL)
		return (NULL);
	while (s[*i] == c)
		*i = *i + 1;
	while (s[*i] && s[*i] != c)
	{
		word[j] = s[*i];
		j++;
		*i = *i + 1;
	}
	word[j] = 0;
	return (word);
}

static void	ft_free_all(char **table, int size)
{
	while (size)
	{
		free(table[size -1]);
		size --;
	}
	free(table);
}

char	**ft_split(char const *s, char c)
{
	char	**table;
	char	*word;
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (s == NULL)
		return (NULL);
	table = (char **)malloc(sizeof(char *) * (ft_wordcount(s, c) + 1));
	if (table == NULL)
		return (NULL);
	while (s[i])
	{
		if (ft_lenword(s, c, i) == 0)
			break ;
		word = ft_nextword(s, c, &i, ft_lenword(s, c, i));
		if (word == NULL)
			return (ft_free_all(table, j), NULL);
		table[j++] = word;
	}
	table[j] = NULL;
	return (table);
}

/* int	main(int nargs, char *vargs[])
{
	char **table;

	if (nargs == 1)
		return (0);

	table = ft_split(vargs[1], ' ');
	while (*table)
	{
		printf("%s\n", *table);
		table++;
	}
	return (0);
} */