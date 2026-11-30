/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_utils.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:25:13 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/30 15:29:24 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"

// clamp to near zero using EPSILON
double	snap_to_zero(double n)
{
	if (fabs(n) >= EPSILON)
		return (n);
	else
		return (0.00);
}

t_object* get_object(t_data* data, t_type type)
{
	t_object *next_obj = NULL;
	next_obj = data->objects;
	while (next_obj)
	{
		if (next_obj->type == type)
			break;
		next_obj = next_obj->next;
	}
	return (next_obj);
}

/*
f = o - c is the displacement vector pointing
from the sphere's center (c)
to the line's starting point (o)
*/
t_vec	get_displacement_vector(t_data *data)
{
	t_vec o_c;
	t_object* obj;

	obj = get_object(data, 0);
	o_c.x = data->cam_pos.x - obj->pos.x;
	o_c.y = data->cam_pos.y - obj->pos.y;
	o_c.z = data->cam_pos.z - obj->pos.z;

	return (o_c);
}

// t_vec get_shadow_displacement_vector(t_data* data)
// {
	
// }
