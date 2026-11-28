/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_plane.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:20:41 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/28 13:21:26 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"
#include "test.h"

// pos = point
// axis = normal vector
// temp sub order(o-p) or (p-o)
double	get_pl_numer(t_data *data)
{
	t_object	*obj;
	t_vec		temp;
	double		numer;

	obj = get_object(data, 1);
	temp = sub_vecs(&(obj->pos), &(data->cam_pos));
	numer = dot_product(&temp, &(obj->axis));
	return (numer);
}

double	get_pl_denom(t_data *data)
{
	t_object	*obj;
	double		denom;

	obj = get_object(data, 1);
	denom = dot_product(&(data->camera.ray.norm_dir), &(obj->axis));
	return (denom);
}

// denom == 0, which is where ray is parallel to the plane
int	is_pl_intersected(t_data *data)
{
	double	denom;

	// Normalize the axis vector
	denom = get_pl_denom(data);
	if (!(isnan(denom)) && fabs(denom) >= EPSILON)
	{
		return (1);
	}
	return (0);
}

double	get_plane_hit_distance(t_data *data)
{
	double	denom;
	double	numer;
	double	t;
	double	NO_HIT;

	NO_HIT = -1.0;
	// Normalize the axis vector
	denom = get_pl_denom(data);
	if (!(isnan(denom)) && fabs(denom) >= EPSILON)
	{
		numer = get_pl_numer(data);
		if (isnan(numer))
			return (NO_HIT);
		t = snap_to_zero(numer / denom);
		if (t >= 0.00)
			return (t);
	}
	return (NO_HIT);
}
