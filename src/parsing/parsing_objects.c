/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_objects.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 22:50:32 by ileongar          #+#    #+#             */
/*   Updated: 2026/10/27 19:50:38 by ileongar         ###   ########.fr       */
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

void add_object(t_data *data, t_object *object)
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


//add_object()

//parsing_sphere

//parsing_cylinder

//parsing_plane