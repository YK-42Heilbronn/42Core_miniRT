/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_objects.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 22:28:44 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 19:07:43 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_object    *object_new(t_type type)
{
    t_object    *object;
    
    object = ft_calloc(1, sizeof(t_object));
    if (!object)
        return (NULL);
    object->type = type;
    return (object);
}

void object_add(t_data *data, t_object *object)
{
    t_object    *last;
    
    if (!data->objects)
    {
        data->objects = object;
        return ;
    }
    last = data->objects;
    while (last->next)
        last = last->next;
    last->next = object;
}

/* frees half-built object first, so the error path cannot leak */

int object_error(t_data *data, t_object *object, char *message)
{
    free(object);
    return (set_error(data, message));
}

void    free_objects(t_object *object)
{
    t_object    *next;
    
    while (object)
    {
        next = object->next;
        free(object);
        object = next;
    }
}
