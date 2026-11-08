/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 17:38:55 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 19:08:23 by ileongar         ###   ########.fr       */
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

int set_error(t_data *data, char *message)
{
    data->error_message = message;
    return (1);
}

int report_error(t_data *data)
{
    write(2, "Error\n", 6);
    if (data->error_line > 0)
    {
        write(2, "line ", 5);
        ft_putnbr_fd(data->error_line, 2);
        write(2, ": ", 2);
    }
    if (data->error_message)
        write(2, data->error_message, ft_strlen(data->error_message));
    write(2, "\n", 1);
    return (1);
}

int validate_scene(t_data *data)
{
    t_object    *object;

    data->error_line = 0;
    if (!data->amb_set)
        return (set_error(data, "scene has no ambient light (A)"));
    if (!data-> cam_set)
        return (set_error(data, "scene has no camera (C)"));
    if (!data->light_set)
        return (set_error(data, "scene has no light (L)"));
    data->cam_dir = normalize_vec(&data->cam_dir); //double check with Yamini, name should be right
    object = data->objects;
    while(object)
    {
        if (object->type != SPHERE)
            object->axis = normalize_vec(&object->axis);
        object = object->next;
    }
    return (0);
}
