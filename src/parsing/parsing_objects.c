/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_objects.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 22:50:32 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 19:45:42 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int parsing_plane(t_data *data, char **token)
{
    t_object    *object;
    
    object = object_new(PLANE);
    if (!object)
        return(set_error(data, "memory allocation failed"));
    if (parsing_vector(token[1], &object->pos))
        return (object_error(data, object, "plane point is not a valid coordinate"));
    if (parsing_direction(token[2], &object->axis))
        return (object_error(data, object, "plane normal must be a non-zero vector, with each component in the range [-1,1]"));
    if (parsing_color(token[3], &object->color))
        return (object_error(data, object, "plane color must consist of three values, each ranging from 0 to 255"));
    object_add(data, object);
    return (0);
}

/* the diameter is halved here, so the renderer only sees a radius */

int parsing_sphere(t_data *data, char **token)
{
    t_object *object;
    
    object = object_new(SPHERE);
    if (!object)
        return(set_error(data, "memory allocation failed"));
    if (parsing_vector(token[1], &object->pos))
        return(object_error(data, object, "sphere center is not a valid coordinate"));
    if(ft_atod(token[2], &object->radius))
        return(object_error(data, object, "sphere diameter is not a valid number"));
    if (object->radius <= 0.0)
        return(object_error(data, object, "sphere diameter must be a positive number"));
    object->radius = object->radius / 2.0;
    if(parsing_color(token[3], &object->color))
        return (object_error(data, object, "sphere color must consist of three values, each ranging from 0 to 255"));
    object_add(data, object);
    return (0);
}

int parsing_cylinder(t_data *data, char **token)
{
    t_object    *object;
    
    object = object_new(CYLINDER);
    if (!object)
        return(set_error(data, "memory allocation failed"));
    if (parsing_vector(token[1], &object->pos))
        return (object_error(data, object, "cylinder center is not a valid coordinate"));
    if (parsing_direction(token[2], &object->axis))
        return (object_error(data, object, "cylinder axis must be a non-zero vector, with each component in the range [-1,1]"));
     if (ft_atod(token[3], &object->radius) || object->radius <= 0.0)
        return(object_error(data, object, "cylinder diameter must be a positive number"));
    object->radius = object->radius / 2.0;
    if (ft_atod(token[4], &object->height) || object->height <= 0.0)
        return(object_error(data, object, "cylinder height must be a positive number"));
    if (parsing_color(token[5], &object->color))
        return (object_error(data, object, "cylinder color must consist of three values, each ranging from 0 to 255"));
    object_add(data, object);
    return (0);
}
