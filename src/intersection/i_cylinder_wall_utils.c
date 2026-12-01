/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_cylinder_wall_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:11:11 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/01 03:56:43 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"

// f(_|) = f - (f.v).v
t_vec	get_cy_wall_f_perpndr(t_vec *f, t_vec *v)
{
	double	dot_result;
	t_vec	vec;

	dot_result = dot_product(f, v);
	vec = scale_vec(*v, dot_result);
	return (sub_vecs(f, &vec));
}

// d(_|) = d - (d.v).v
t_vec	get_cy_wall_d_perpndr(t_vec *d, t_vec *v)
{
	double	dot_result;
	t_vec	vec;

	dot_result = dot_product(d, v);
	vec = scale_vec(*v, dot_result);
	return (sub_vecs(d, &vec));
}

// step1:
// here a = d(_|)**2
// d(_|) = d - (d.v).v
double	get_cy_wall_quad_coeff_a(t_ray *ray, t_object *obj)
{
	t_vec	d_perpndr;
	t_vec	d;
	t_vec	v;

	d = ray->norm_dir; // ray dir vector
	v = obj->axis;     // cylinder axis
	d_perpndr = get_cy_wall_d_perpndr(&d, &v);
	// dot product of ray_dir to itself
	return (dot_product(&d_perpndr, &d_perpndr));
}

// here b = 2 . f(_|) . d(_|)
// d(_|) = d - (d.v).v
// f(_|) = f - (f.v).v
double	get_cy_wall_quad_coeff_b(t_ray *ray, t_object *obj)
{
	t_vec	f;
	t_vec	v;
	t_vec	d;
	t_vec	f_perpndr;
	t_vec	d_perpndr;

	f = get_displacement_vector(ray, obj); // displacement vector
	v = obj->axis;                         // cylinder axis
	d = ray->norm_dir;                     // ray dir vector
	f_perpndr = get_cy_wall_f_perpndr(&f, &v);
	d_perpndr = get_cy_wall_d_perpndr(&d, &v);
	return (2 * (dot_product(&d_perpndr, &f_perpndr)));
}

// c = f(_|)**2 - r**2
// f(_|) = f - (f.v).v
double	get_cy_wall_quad_coeff_c(t_ray *ray, t_object *obj)
{
	double	dot_l_sqr;
	t_vec	f;
	t_vec	v;
	t_vec	f_perpndr;

	// determine detriminant = b2-4ac
	// data->camera.ray.norm_dir
	f = get_displacement_vector(ray, obj); // displacement vector
	v = obj->axis;                         // cylinder axis
	f_perpndr = get_cy_wall_f_perpndr(&f, &v);
	// l2-r2
	dot_l_sqr = dot_product(&f_perpndr, &f_perpndr);
	return (dot_l_sqr - pow(obj->radius, 2));
}
