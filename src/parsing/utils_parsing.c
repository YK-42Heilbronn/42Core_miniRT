/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_parsing.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 17:38:55 by ileongar          #+#    #+#             */
/*   Updated: 2026/10/29 22:05:09 by ileongar         ###   ########.fr       */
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

/* 
** only owns what parser allocated. When the renderer is plugged in, it
** will add its mlx teardown here or wrap this in its own exit routine
*/

void free_data(t_data *data)
{
    free_objects(data->objects);
    data->objects = NULL;
}
