/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_sprintf.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/26 04:14:15 by judescha          #+#    #+#             */
/*   Updated: 2025/02/03 11:59:30 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_sprintf.h"

static char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	i = 0;
	while (s[i] != (char)c)
	{
		if (s[i] == '\0')
			return (NULL);
		i++;
	}
	return ((char *)&s[i]);
}

static int	sprintf_c(char *str, int c, int i)
{
	str[i] = c;
	str[i + 1] = '\0';
	return (1);
}

static int	else_percent(char *str, int i, char input)
{
	i += sprintf_c(str, '%', i);
	i += sprintf_c(str, input, i);
	return (2);
}

static int	input_type(char *str, const char *input, va_list args, int i)
{
	if (*input == 'c')
		i += sprintf_c(str, va_arg(args, int), i);
	else if (*input == 's')
		i += sprintf_s(str, va_arg(args, char *), i);
	else if (*input == 'p')
		i += sprintf_p(str, va_arg(args, void *), i);
	else if (*input == 'd' || *input == 'i')
		i += sprintf_d_i(str, va_arg(args, int), i);
	else if (*input == 'u')
		i += sprintf_u(str, va_arg(args, unsigned int), i);
	else if (*input == 'x')
		i += sprintf_x(str, va_arg(args, unsigned int), i);
	else if (*input == 'X')
		i += sprintf_upper_x(str, va_arg(args, unsigned int), i);
	else
		i += sprintf_c(str, '%', i);
	str[i + 1] = '\0';
	return (i);
}

int	ft_sprintf(char *str, const char *input, ...)
{
	va_list	args;
	size_t	i;

	i = 0;
	if (!input)
		return (-1);
	va_start(args, input);
	while (*input != '\0')
	{
		if (*input == '%')
		{
			input++;
			if (*input == '\0')
				return (-1);
			if (ft_strchr("cspdiuxX%", *input))
				i += input_type(str, input, args, i);
			else
				i += else_percent(str, i, *input);
		}
		else
			i += sprintf_c(str, *input, i);
		input++;
	}
	va_end(args);
	return (i);
}
