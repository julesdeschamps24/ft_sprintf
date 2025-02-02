/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/27 04:08:10 by judescha          #+#    #+#             */
/*   Updated: 2025/02/02 16:12:17 by poney53          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
#include <stdio.h>
#include <stdbool.h>

//*.c
int ft_printf_d_i(char *str, int d, int j);
int ft_printf_x(unsigned int x);
int ft_printf_upper_x(unsigned int X);
void r_null(char *str, int j);
int ft_printf_s(char *str, char *s, int j);
int ft_sprintf(char *str, const char *input, ...);
void int_min(char *s, int i);
void r_nil(char *str, int i);
int ft_printf_p(char *str, void *p, int i);
int ft_printf_u(char *s, unsigned int u, int i);
int sprintf_c(char *str, int c, int i);

#endif
