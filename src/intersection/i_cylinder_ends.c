/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_cylinder_ends.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 13:42:43 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 12:36:13 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"

/*
side = 0, top || side = 1, bottom
numer_top = (-f.v - h/2)
numer_bottom = (-f.v + h/2)
f = O(cam) - C(obj center)
*/
double	get_cy_ends_numer(t_ray *ray, t_object *obj, int side)
{
	double	numer;

	t_vec f, v;
	f = get_displacement_vector(ray, obj);
	v = obj->axis;
	if (side == 0)
		numer = (obj->height / 2) - dot_product(&f, &v) ;
	else
		numer = - (obj->height / 2) - dot_product(&f, &v);
	return (numer);
}

// d.v
double	get_cy_ends_denom(t_ray *ray, t_object *obj)
{
	double	denom;

	denom = dot_product(&(ray->norm_dir), &(obj->axis));
	return (denom);
}

// denom == 0, which is where ray is parallel to the plane
int	is_cy_ends_intersected(t_ray *ray, t_object *obj)
{
	double	denom;

	// Normalize the axis vector
	denom = get_cy_ends_denom(ray, obj);
	if (!(isnan(denom)) && fabs(denom) >= EPSILON)
	{
		return (1);
	}
	return (0);
}

/*
if distance(u) = hitpoint - disk center <= r: color it
disk center = C+(h/2)v (top)
disk center = C-(h/2)v (bottom)
C is cylinder center
*/
// @TODO: rewrite the code logic
double  clip_ends(t_ray *ray, t_object *obj, double hit, int side)
{
    t_vec   cap_center, d_vec, point, diff, scaled_norm;
    double  dist_sq;

    if (hit <= EPSILON)
        return (NO_HIT);
    d_vec = scale_vec(obj->axis, obj->height / 2.0);
    if (side == 0)
        cap_center = add_vecs(&obj->pos, &d_vec);
    else
	{
		cap_center = sub_vecs(&obj->pos, &d_vec);
	}
	scaled_norm = scale_vec(ray->norm_dir, hit);
    point = add_vecs(&ray->origin, &(scaled_norm));
    diff = sub_vecs(&point, &cap_center);
    dist_sq = dot_product(&diff, &diff);
    if (dist_sq <= pow(obj->radius, 2))
        return (hit);
    return (NO_HIT);
}

// /*
// to clip ends of the cylinder where they are defined on infinite plane,
// we use the distance measurement between the center of the ends which has
// circular shape, with the radius of the ends. this mathematical relation between these 2
// properties of the cylinder are very convinient to render the cylinder top
// & bottom ends
// -------------------------------------------------------------------------

// */
// double clip_ends()
// {
// }

double	get_cy_ends_hit_distance(t_ray *ray, t_object *obj, int side)
{
	double	denom;
	double	numer;
	double	t;

	// Normalize the axis vector
	denom = get_cy_ends_denom(ray, obj);
	if (!(isnan(denom)) && fabs(denom) >= EPSILON)
	{
		numer = get_cy_ends_numer(ray, obj, side);
		if (isnan(numer))
			return (NO_HIT);
		t = numer / denom;
		return (clip_ends(ray, obj, t, side));
	}
	return (NO_HIT);
}
