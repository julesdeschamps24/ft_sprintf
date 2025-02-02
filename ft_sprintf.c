/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_sprintf.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/26 04:14:15 by judescha          #+#    #+#             */
/*   Updated: 2025/02/02 16:13:19 by poney53          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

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

static int	else_percent(int i, char input)
{
	i += write(1, "%", 1);
	i += write(1, &(input), 1);
	return (i);
}

static int	input_type(char *str, const char *input, va_list args, int i)
{
	if (*input == 'c')
		i += sprintf_c(str, va_arg(args, int), i);
	else if (*input == 's')
		i += ft_printf_s(str, va_arg(args, char *), i);
	else if (*input == 'p')
		i += ft_printf_p(str, va_arg(args, void *), i);
	else if (*input == 'd' || *input == 'i')
		i += ft_printf_d_i(str, va_arg(args, int), i);
	else if (*input == 'u')
		i += ft_printf_u(str, va_arg(args, unsigned int), i);
	// else if (*input == 'x')
		// i += ft_printf_x(va_arg(args, unsigned int));
	// else if (*input == 'X')
		// i += ft_printf_upper_x(va_arg(args, unsigned int));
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
				i += else_percent(i, *input);
		}
		else
			i += sprintf_c(str, *input, i);
		input++;
	}
	va_end(args);
	return (i);
}

int	main(void)
{
	char	*str;
	unsigned int		i;
	char	f[4] = "fsa";

	str = malloc(sizeof(char) * 40);
	i = 1;
	//f = "fsa";
	ft_sprintf(str, "ng: %d", i);
	printf("og: %d\n", i);
	printf("%s\n", str);
	return (0);
}
