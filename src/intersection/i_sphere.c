/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_sphere.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 17:19:20 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/25 13:40:54 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"
// #include "ray.h"
// #include "vector.h"

double get_determinant(t_data* data, t_sphere* sphere)
{
	// determine detriminant = b2-4ac
	double a = get_quad_coeff_a(data, sphere);
	double b = get_quad_coeff_b(data, sphere);
	double c = get_quad_coeff_c(data, sphere);

	double delta = square(b) - (4*a*c);
	return (delta);
}

// step2:
int is_intersected(t_data* data, t_sphere *sphere)
{
	double delta = get_determinant(data, sphere);
	if (delta >= 0)
		return (1);
	return (0);
}

// step3:
void distances_from_cam()
{
	// t1 and t2:
}

void sphere(t_data *data, t_result_obj* result_obj)
{
	if (is_intersected(data, &(result_obj->result_sphere)));
		printf("color it\n");
}
