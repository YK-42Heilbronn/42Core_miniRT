/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_objects.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 22:50:32 by ileongar          #+#    #+#             */
/*   Updated: 2026/10/27 20:08:32 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include 'minirt.h'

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
    last = d->objects;
    while (last->next)
        last = last->next;
    last->next = object;
}

/* the diameter is halved here, so the renderer only sees a radius */

int parse_sphere(t_data *data, char **tok)
{
    
}



//parsing_cylinder

//parsing_plane