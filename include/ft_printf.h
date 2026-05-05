/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 14:07:03 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/01/21 15:08:00 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>
# include <ctype.h>
# include <string.h>
# include <strings.h>
# include <stdint.h>
# include <limits.h>

typedef struct s_args
{
	int		l_ad;
	char	pad;
	int		prec;
	int		has_prec;
	int		fmw;
	int		altf;
	char	sign;
	char	conv;
	int		fd;
}		t_args;

//libft
size_t	ft_strlen(const char *str);
void	ft_bzero(void *s, size_t n);
char	*ft_strchr(const char *s, int c);
void	*ft_calloc(size_t nmemb, size_t size);
int		ft_isdigit(int c);
//printf.c
int		ft_printf(const char *str, ...);
int		ft_dprintf(int fd, const char *str, ...);
//handling.c
void	ft_printnext(va_list *args, int *j, t_args *wargs);
int		ft_writemove(char c, int *j, int fd);
int		ft_valid(const char *str, int *i, t_args *wargs);
int		ft_atoif(const char *str, int *i);
void	ft_flags(t_args *wargs, char c);
//print_decimal.c
ssize_t	ft_putnbr_u(long n, t_args *wargs);
int		ft_digits_u(long n);
int		ft_prec_pad(long n, t_args *wargs);
void	ft_printnbr(long n, t_args *wargs, int *j);
int		ft_fmw_pad(long n, t_args *wargs);
//print_hex.c
ssize_t	ft_putnbr_h(unsigned int hex, char x, t_args *wargs);
int		ft_digits_h(unsigned int hex);
ssize_t	ft_putprefix(char x, t_args *wargs);
ssize_t	ft_hex_prepad(t_args *wargs, int fmw_pad, int prec_pad, char x);
void	ft_printhex(unsigned hex, t_args *wargs, int *j, char x);
//print_ptr.c
int		ft_digits_ptr(uintptr_t hex);
int		ft_putptr(uintptr_t pointer, t_args *wargs);
void	ft_printptr(uintptr_t pointer, t_args *wargs, int *j);
//print_text.c
void	ft_printchar(char c, t_args *wargs, int *j);
ssize_t	ft_putnstr(char *s, size_t n, t_args *wargs);
void	ft_printstr(char *s, t_args *wargs, int *j);

#endif
