/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_sphere_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:01:35 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/28 19:48:23 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"
#include "test.h"

// step1:
// a = d**2
double	get_sp_quad_coeff_a(t_data *data)
{
	// dot product of ray_dir to itself
	return (dot_product(&(data->camera.ray.norm_dir),
			&(data->camera.ray.norm_dir)));
}

// b = 2.l.d
double	get_sp_quad_coeff_b(t_data *data)
{
	t_vec	l;
	t_vec	d;

	// 2.l.d
	l = get_displacement_vector(data);
	d = data->camera.ray.norm_dir;
	return (2 * (dot_product(&l, &d)));
}

// c = l**2 - r**2
double	get_sp_quad_coeff_c(t_data *data)
{
	t_vec		l;
	double		dot_l_sqr;
	t_object	*obj;

	// l2-r2
	l = get_displacement_vector(data);
	dot_l_sqr = dot_product(&l, &l);
	obj = get_object(data, 0);
	if (TEST_INTER_SP)
	{
		print_vec(&l, "dis_vec");
		printf("l.l: %10.9f, r2: %10.9f\n", dot_l_sqr, pow(obj->radius, 2.0));
	}
	return (dot_l_sqr - pow(obj->radius, 2.0));
}

