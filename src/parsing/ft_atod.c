/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atod.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 14:41:57 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 19:32:03 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int handle_sign(const char *str, int *sign)
{
    *sign = 1;
    if (*str == '-')
    {
        *sign = -1;
        return (1);
    }
    if (*str == '+')
        return (1);
    return (0);
}

int handle_digits(const char *str, double *value, int *count)
{
    int i;

    i = 0;
    *count = 0;
    while (str[i] >= '0' && str[i] <= '9')
    {
        *value = *value * 10.0 + (double)(str[i] - '0');
        i++;
        (*count)++;
    }
    return (i);
}

int handle_fraction(const char *str, double *value, int *count)
{
    int i;
    double scale;
    
    i = 0;
    scale = 0.1;
    *count = 0;
    while (str[i] >= '0' && str[i] <= '9')
    {
        *value = *value + (double)(str[i] - '0') * scale;
        scale = scale * 0.1;
        i++;
        (*count)++;
    }
    return (i);
}

int ft_atod(const char *str, double *output)
{
    double  value;
    int     sign;
    int     i;
    int     n1;
    int     n2;
    
    if (!str || !*str)
        return (1);
    value = 0.0;
    n2 = 0;
    i = handle_sign(str, &sign);
    i += handle_digits(str + i, &value, &n1);
    if (str[i] == '.')
        i += handle_fraction(str + i + 1, &value, &n2) + 1;
    if (str[i] != '\0' || n1 + n2 == 0)
        return (1);
    *output = value * (double)sign;
    return (0);
}
