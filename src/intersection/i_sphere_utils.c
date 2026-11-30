/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_sphere_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:01:35 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/30 18:46:25 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"
#include "test.h"

// step1:
// a = d**2
double	get_sp_quad_coeff_a(t_ray* ray)
{
	// dot product of ray_dir to itself
	return (dot_product(&(ray->norm_dir),
			&(ray->norm_dir)));
}

// b = 2.l.d
double	get_sp_quad_coeff_b(t_ray* ray, t_object* obj)
{
	t_vec	l;
	t_vec	d;

	// 2.l.d
	l = get_displacement_vector(ray, obj);
	d = ray->norm_dir;
	return (2 * (dot_product(&l, &d)));
}

// c = l**2 - r**2
double	get_sp_quad_coeff_c(t_ray* ray, t_object* obj)
{
	t_vec		l;
	double		dot_l_sqr;

	// l2-r2
	l = get_displacement_vector(ray, obj);
	dot_l_sqr = dot_product(&l, &l);
	if (TEST_INTER_SP)
	{
		print_vec(&l, "dis_vec");
		printf("l.l: %10.9f, r2: %10.9f\n", dot_l_sqr, pow(obj->radius, 2.0));
	}
	return (dot_l_sqr - pow(obj->radius, 2.0));
}

