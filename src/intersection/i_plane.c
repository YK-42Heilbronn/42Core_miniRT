/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_plane.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:20:41 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/27 20:43:38 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"

// pos = point
// axis = normal vector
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
double	is_pl_intersected(t_data *data)
{
	double	denom;
	double	numer;
	double	t;

	// Normalize the axis vector
	denom = get_pl_denom(data);
	if (!(isnan(denom)) && fabs(denom) >= EPSILON)
	{
		numer = get_pl_numer(data);
		t = numer / denom;
		if (t > EPSILON)
			return (t);
	}
	return (-1);
}

// void plane(t_data* data, t_result_obj* result_obj)
// {
// 	if (is_intersected(data, &(result_obj->result_plane)))
// 		printf("color it\n");
// }
