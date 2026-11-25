/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_cylinder_ends.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 13:42:43 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/25 16:16:40 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"

// @TODO
// pos = point
// axis = normal vector
double get_numer(t_data* data, t_plane* plane)
{
	t_object* obj;
	t_vec temp;
	double numer;

	obj = get_object(data, 1);
	temp = sub_vecs(&(obj->pos), &(data->cam_pos));
	numer = dot_product(&temp, &(obj->axis));

	return (numer);
}

double get_denom(t_data* data, t_plane* plane)
{
	t_object* obj;
	t_vec temp;
	double denom;

	obj = get_object(data, 1);
	denom = dot_product(&(data->camera.ray.norm_dir), &(obj->axis));

	return (denom);
}

int is_intersected(t_data* data, t_plane* plane)
{
	double denom;
	double numer;
	double t;

	denom  = get_denom(data, plane);
	if (denom > 0)
	{
		numer = get_numer(data, plane);
		t = numer / denom;

		if (t>=0)
			return(1);
		else
			return(0);
	}
	return(0);
}

void plane(t_data* data, t_result_obj* result_obj)
{
	if (is_intersected(data, &(result_obj->result_plane)))
		printf("color it\n");
}
