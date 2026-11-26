/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_sphere.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 17:19:20 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/26 15:44:23 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"
// #include "ray.h"
// #include "vector.h"

double get_determinant(t_data* data)
{
	double a = get_quad_coeff_a(data);
	double b = get_quad_coeff_b(data);
	double c = get_quad_coeff_c(data);

	// determine detriminant = b2-4ac
	// printf("a: %0.2f, b: %0.2f, c: %0.2f\n", a, b, c);
	double delta = pow(b, 2.0) - (4*a*c);
	return (delta);
}

// step2:
int is_sp_intersected(t_data* data)
{
	double delta = get_determinant(data);
	if (!isnan(delta) && delta >= 0)
		return (1);
	return (0);
}

// // step3:
// void distances_from_cam()
// {
// 	// t1 and t2:
// }

// void sphere(t_data *data, t_intersect* obj_inter)
// {
// 	obj_inter->intersected = is_intersected(data);
// 	if (obj_inter->intersected);
// 		printf("color it\n");
// }


