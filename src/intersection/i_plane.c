/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_plane.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:20:41 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 18:38:53 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"
#include "test.h"

// pos = point
// axis = normal vector
// temp sub order(o-p) or (p-o)
double	get_pl_numer(t_ray* ray, t_object* obj)
{
	t_vec		temp;
	double		numer;

	temp = sub_vecs(&(obj->pos), &(ray->origin));
	numer = dot_product(&temp, &(obj->axis));
	return (numer);
}

double	get_pl_denom(t_ray* ray, t_object* obj)
{
	double		denom;

	denom = dot_product(&(ray->norm_dir), &(obj->axis));
	return (denom);
}

// denom == 0, which is where ray is parallel to the plane
int	is_pl_intersected(t_ray* ray, t_object* obj)
{
	double	denom;

	// Normalize the axis vector
	denom = get_pl_denom(ray, obj);
	if (!(isnan(denom)) && fabs(denom) >= EPSILON)
	{
		return (1);
	}
	return (0);
}

double	get_plane_hit_distance(t_ray* ray, t_object* obj)
{
	double	denom;
	double	numer;
	double	t;

	// Normalize the axis vector
	denom = get_pl_denom(ray, obj);
	if (fabs(dot_product(&(obj->axis), &(ray->norm_dir))) < EPSILON)
		return (NO_HIT);
	if (!(isnan(denom)) && fabs(denom) >= EPSILON)
	{
		numer = get_pl_numer(ray, obj);
		t = snap_to_zero(numer / denom);
		if (t >= 0.00)
			return (t);
	}
	return (NO_HIT);
}
