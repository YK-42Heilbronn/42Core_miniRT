/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_cylinder_wall.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 13:06:57 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/02 15:37:17 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"

/*
1. calculate the hit point at given
	t > 0
		calculate m for both t1 & t2
	t == 0
		only one t
2. calculate m
	m = (p - c).v
	where
		p = hit point
		c = cylinder center
		v = cylinder axis
3. if -h/2 < m < h/2, then color it
*/

double	get_cy_wall_determinant(t_ray *ray, t_object *obj)
{
	double	delta;

	double a, b, c;
	// determine detriminant = b2-4ac
	a = get_cy_wall_quad_coeff_a(ray, obj);
	b = get_cy_wall_quad_coeff_b(ray, obj);
	c = get_cy_wall_quad_coeff_c(ray, obj);
	delta = pow(b, 2) - (4 * a * c);
	return (delta);
}

int	is_cy_wall_intersected(t_ray *ray, t_object *obj)
{
	double	delta;

	delta = get_cy_wall_determinant(ray, obj);
	if (!isnan(delta) && delta > EPSILON)
		return (1);
	return (0);
}

// step2:
static int	is_within_cy_wall_height(t_ray *ray, t_object *obj, double t)
{
	t_vec	dir_vec;
	t_vec	hit_point;
	t_vec	p_c;
	double	m;

	dir_vec = scale_vec(ray->norm_dir, t);
	hit_point = add_vecs(&ray->origin, &dir_vec);
	p_c = sub_vecs(&hit_point, &obj->pos);
	m = dot_product(&p_c, &obj->axis);
	return (fabs(m) <= obj->height / 2.0);
}
double	clip_cy_wall(t_ray *ray, t_object *obj, double t1, double t2)
{
	if (t1 > EPSILON && is_within_cy_wall_height(ray, obj, t1))
		return (t1);
	if (t2 > EPSILON && is_within_cy_wall_height(ray, obj, t2))
		return (t2);
	return (NO_HIT);
}

// step1&3:
double	get_cy_wall_hit_distance(t_ray *ray, t_object *obj)
{
	double delta, t1, t2, a, b;
	delta = get_cy_wall_determinant(ray, obj);
	a = get_cy_wall_quad_coeff_a(ray, obj);
	b = get_cy_wall_quad_coeff_b(ray, obj);
	if (TEST_INTER_CY)
	{
		printf("delta: %10.9f, a: %10.9f\n", delta, a);
	}
	if (delta < 0.0 || isnan(a) || isnan(b) || a < EPSILON)
		return (NO_HIT);
	t1 = (-b - (sqrt(delta))) / (2 * a);
	t2 = (-b + (sqrt(delta))) / (2 * a);
	// if (TEST_INTER_CY)
	// 	printf("t1: %10.9f, t2: %10.9f\n", t1, t2);
	// if (t1 > EPSILON)
	// 	return (t1);
	// if (t2 > EPSILON)
	// 	return (t2);
	return (clip_cy_wall(ray, obj, t1, t2));
}
