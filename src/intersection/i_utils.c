/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_utils.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:25:13 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 02:26:41 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"
#include "test.h"

// clamp to near zero using EPSILON
double	snap_to_zero(double n)
{
	if (isnan(n))
		return (NAN);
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

t_object* get_object_by_ind(t_data* data, int ind)
{
	t_object *next_obj = NULL;
	next_obj = data->objects;
	while (next_obj)
	{
		if (next_obj->index == ind)
			break;
		next_obj = next_obj->next;
	}
	return (next_obj);
}

int get_objects_len(t_object** head)
{
	t_object* next;

	next = *head;
	if (!next)
		return (0);
	while (next->next)
	{
		next = next->next;
	}
	return ((next->index)+1);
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

double hit_distance_per_obj(t_ray* ray, t_object* obj)
{
	double hit;

	switch (obj->type)
	{
		case (SPHERE):
			hit = get_sphere_hit_distance(ray, obj);
			break;
		case (PLANE):
			hit = get_plane_hit_distance(ray, obj);
			break;
		case (CYLINDER):
			hit = get_cylinder_hit_distance(ray, obj);
			break;
		default:
			hit = NO_HIT;
			break;
	}
	return (hit);
}

