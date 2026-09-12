/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 17:38:55 by ileongar          #+#    #+#             */
/*   Updated: 2026/09/12 21:31:13 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/* digits only, 0-255, converted straingt into [0.0, 1.0] range */

int ft_atou(const char *str, double *output)
{
    int i;
    int value;
    
    i = 0;
    value = 0;
    while (str[i] >= '0' && str[i] <= '9')
    {
        value = value * 10 + (str[i] - '0');
        if (value > 255)
            return (1);
        i++;
    }
    if (i == 0 || str[i] != '\0')
        return (1);
    *output = (double)value / 255.0;
    return (0);
}

