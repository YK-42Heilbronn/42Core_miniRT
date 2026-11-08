/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_elements.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/27 21:22:15 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 19:32:51 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int parsing_ambient(t_data *data, char **token)
{
    if (data->amb_set)
        return (set_error(data, "ambient lightning (A) declared more than once"));
    if (ft_atod(token[1], &data->amb_ratio))
        return (set_error(data, "ambient ratio is not a valid number"));
    if (data->amb_ratio < 0.0 || data->amb_ratio > 1.0)
        return(set_error(data, "ambient ratio must be in the range [0.0, 1.0]"));
    if (parsing_color(token[2], &data->amb_color))
        return (set_error(data, "ambient color must consist of three values, each ranging from 0 to 255"));
    data->amb_set = 1;
    return (0);
}

/* RGB field of L is unused in the mandatory part, but it is present in the subject#s own example scene, so it must be stored */

int parsing_light(t_data *data, char **token)
{
    if (data->light_set)
        return (set_error(data, "light (L) declared more than once"));
    if (parsing_vector(token[1], &data->light_pos))
        return (set_error(data, "light coordinates are not valid numbers"));
    if (ft_atod(token[2], &data->light_ratio))
        return (set_error(data, "light brightness is not a valid number"));
    if (data->light_ratio < 0.0 || data->light_ratio > 1.0)
        return (set_error(data, "light brightness must be in the range [0.0, 1.0]"));
    if(parsing_color(token[3], &data->light_color))
        return (set_error(data, "light color must consist of three values, each ranging from 0 to 255"));
    data->light_set = 1;
    return (0);
}

int parsing_camera(t_data *data, char **token)
{
    if (data->cam_set)
        return (set_error(data, "camera (C) declared more than once"));
    if (parsing_vector(token[1], &data->cam_pos))
        return (set_error(data, "camera coordinates are not valid numbers"));
    if (parsing_direction(token[2], &data->cam_dir))
        return (set_error(data, "camera orientation must be a non-zero vector, with each component in the range [-1,1]"));
    if (ft_atod(token[3], &data->fov))
        return (set_error(data, "camera FOV is not a valid number"));
    if (data->fov < FOV_MIN || data->fov > FOV_MAX)
        return (set_error(data, "camera FOV must be in the range [0, 180]"));
    data->cam_set = 1;
    return (0);
}
