/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 13:27:45 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/06/12 16:48:21 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>
# include <ctype.h>
# include <string.h>
# include <strings.h>
# include <stdint.h>
# include <limits.h>
# include <fcntl.h>
# include <errno.h>

char	*ft_strdup(char *src);
char	*ft_strjoin(char const *s1, char const *s2);
size_t	ft_strlen(const char *str);
char	*ft_strchr(const char *s, int c);

char	*trim(char *ret);
char	*fill_ret(char *bag, char *ret, int fd, ssize_t *br);
char	*get_next_line(int fd);
char	*emergency_exit(char **ret, char **bag);

#endif