/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_cylinder_wall_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:11:11 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/25 16:12:21 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"

// f(_|) = f - (f.v).v
t_vec get_f_perpndr(t_vec* f, t_vec* v)
{
	double dot_result;
	t_vec vec;

	dot_result = dot_product(f, v);
	vec = scale_vec(*v, dot_result);

	return (sub_vecs(f, &vec));
}

// d(_|) = d - (d.v).v
t_vec get_d_perpndr(t_vec* d, t_vec* v)
{
	double dot_result;
	t_vec vec;

	dot_result = dot_product(d, v);
	vec = scale_vec(*v, dot_result);

	return (sub_vecs(d, &vec));
}

// step1:
// here a = d(_|)**2
// d(_|) = d - (d.v).v
double	get_cy_quad_coeff_a(t_vec* d_perpndr)
{
	// dot product of ray_dir to itself
	return (dot_product(d_perpndr, d_perpndr));
}

// here b = 2 . f(_|) . d(_|)
// d(_|) = d - (d.v).v
// f(_|) = f - (f.v).v
double	get_cy_quad_coeff_b(t_vec* d_perpndr, t_vec* f_perpndr)
{
	return (2 * (dot_product(d_perpndr, f_perpndr)));
}

// c = f(_|)**2 - r**2
// f(_|) = f - (f.v).v
double	get_cy_quad_coeff_c(t_data *data, t_vec* f_perpndr)
{
	double		dot_l_sqr;
	t_object	*obj;

	// l2-r2
	dot_l_sqr = dot_product(f_perpndr, f_perpndr);
	obj = get_object(data, 0);
	return (dot_l_sqr - square(obj->radius));
}
