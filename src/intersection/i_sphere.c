/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_sphere.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 17:19:20 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 06:02:22 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"

// #include "ray.h"
// #include "vector.h"

// snap to zero returns NAN in case of nan value is an argument
double	get_sp_determinant(t_ray* ray, t_object* obj)
{
	double	a;
	double	b;
	double	c;
	double	delta;

	a = get_sp_quad_coeff_a(ray);
	b = get_sp_quad_coeff_b(ray, obj);
	c = get_sp_quad_coeff_c(ray, obj);
	if (isnan(a))
		printf("a is nan\n");
	if (isnan(b))
		printf("b is nan\n");
	if (isnan(c))
		printf("c is nan\n");
	// determine detriminant = b2-4ac
	delta = pow(b, 2.0) - (4 * a * c);
	if (TEST_INTER_SP)
	{
		printf("a: %10.9f, b: %10.9f, c: %10.9f\n", a, b, c);
		printf("delta: %10.9f\n", snap_to_zero(delta));
	}
	return (snap_to_zero(delta));
}

// step2:
int	is_sp_intersected(t_ray* ray, t_object* obj)
{
	double	delta;

	delta = get_sp_determinant(ray, obj);
	if (!isnan(delta) && delta >= 0.0)
		return (1);
	return (0);
}

// step3:
// t1 and t2:
// -b+-rt(delta)/2a
double	get_sphere_hit_distance(t_ray* ray, t_object* obj)
{
	double delta, t1, t2, a, b;

	delta = get_sp_determinant(ray, obj);
	a = get_sp_quad_coeff_a(ray);
	b = get_sp_quad_coeff_b(ray, obj);
	if (TEST_INTER_SP)
	{
		printf("delta: %10.9f, a: %10.9f, b: %10.9f\n", delta, a, b);
	}
	if (isnan(delta) ||
		isnan(a) ||
		isnan(b) ||
		delta < 0.0 ||
		a < EPSILON)
		return (NO_HIT);
	// @V1
	// t1 = snap_to_zero((-b-(sqrt(delta)))/(2*a));
	// t2 = snap_to_zero((-b+(sqrt(delta)))/(2*a));
	// @V2
	t1 = (-b - (sqrt(delta))) / (2 * a);
	t2 = (-b + (sqrt(delta))) / (2 * a);
	if (TEST_INTER_SP)
		printf("t1: %10.9f, t2: %10.9f\n", t1, t2);
	// @V1
	// // t1, t2 < 0, no hit
	// // t1, t2 >= 0 is only valid cases
	// if (t1 >= 0.0 && t2 >= 0.0)
	// {
	// 	// both positive case
	// 	if (t1 > 0.0 && t2 > 0.0)
	// 	{
	// 		return (t1);
	// 	}
	// 	// if (t1 == 0.0 || t2 == 0.0)
	// 	// {
	// 		// // both are zero: not counted hit, a degenerate case
	// 		// if (t1 == 0 && t2 == 0)
	// 		// ray cam origin on surface, the exit point is an intersection
	// 		// if (t1 == 0 && t2 > 0)
	// 	if (t1 == 0.0 && t2 > t1)
	// 		return (t2);
	// 	// }
	// }
	// // t1 || t2 negv, camera inside sphere: one posv & one negv
	// if (t1 < 0.0 && t2 > 0.0)
	// {
	// 	return (t2);
	// }
	// // // ray touches exactly at surface point, no intersection
	// // if (t1 < 0 && t2 == 0)
	// return (NO_HIT);
	// @V2
	if (t1 > EPSILON)
		return (t1);
	if (t2 > EPSILON)
		return (t2);
	return (NO_HIT);
}

// void sphere(t_data *data, t_intersect* obj_inter)
// {
// 	obj_inter->intersected = is_intersected(data);
// 	if (obj_inter->intersected);
// 		printf("color it\n");
// }
