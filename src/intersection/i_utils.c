/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_utils.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:25:13 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/30 19:55:06 by ykonka           ###   ########.fr       */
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

int get_objects_len(t_object** head)
{
	int i;
	t_object* next;

	i = 0;
	next = *head;
	while (next)
	{
		i++;
		next = next->next;
	}
	return (i);
}

/*
f = o - c is the displacement vector pointing
from the sphere's center (c)
to the line's starting point (o)
*/
t_vec	get_displacement_vector(t_ray* ray, t_object* obj)
{
	t_vec o_c;

	o_c.x = ray->origin.x - obj->pos.x;
	o_c.y = ray->origin.y - obj->pos.y;
	o_c.z = ray->origin.z - obj->pos.z;

	return (o_c);
}

double hit_distance_per_obj(t_data* data, int o_type)
{
	double hit;

	switch (o_type)
	{
		case (0):
			hit = get_sphere_hit_distance(&(data->camera.ray), get_object(data, o_type));
			break;
		case (1):
			hit = get_plane_hit_distance(&(data->camera.ray), get_object(data, o_type));
			break;
		default:
			hit = -1.0;
			break;
	}
	return (hit);
}
