/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 22:28:44 by ileongar          #+#    #+#             */
/*   Updated: 2026/10/27 20:11:31 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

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

/* 
** only owns what parser allocated. When the renderer is plugged in, it
** will add its mlx teardown here or wrap this in its own exit routine
*/

void free_data(t_data *data)
{
    free_objects(data->objects);
    data->objects = NULL;
}

void free_split(chat **token)
{
    int i;

    if (!array)
        return ;
    i = 0;
    while (array[i])
    {
        free(array[i]);
        i++;
    }
    free(array);
}
