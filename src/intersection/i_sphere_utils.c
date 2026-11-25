/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_sphere_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:01:35 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/25 14:50:19 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"

/*
f = o - c is the displacement vector pointing
from the sphere's center (c)
to the line's starting point (o)
*/
void	set_displacement_vector(t_data *data, t_sphere *sphere)
{
	sphere->co_sc.x = data->cam_pos.x - data->camera.ray.norm_dir.x;
	sphere->co_sc.x = data->cam_pos.x - data->camera.ray.norm_dir.x;
	sphere->co_sc.x = data->cam_pos.x - data->camera.ray.norm_dir.x;
}

// step1:
double	get_quad_coeff_a(t_data *data, t_sphere *sphere)
{
	// dot product of ray_dir to itself
	return (dot_product(&(data->camera.ray.norm_dir),
			&(data->camera.ray.norm_dir)));
}

double	get_quad_coeff_b(t_data *data, t_sphere *sphere)
{
	t_vec	l;
	t_vec	d;

	// 2. l.d
	set_displacement_vector(data, sphere);
	l = sphere->co_sc;
	d = data->camera.ray.norm_dir;
	return (2 * (dot_product(&l, &d)));
}

double	get_quad_coeff_c(t_data *data, t_sphere *sphere)
{
	t_vec		l;
	double		dot_l_sqr;
	t_object	*obj;

	// l2-r2
	set_displacement_vector(data, sphere);
	l = sphere->co_sc;
	dot_l_sqr = dot_product(&l, &l);
	obj = get_object(data, 0);
	return (dot_l_sqr - square(obj->radius));
}
