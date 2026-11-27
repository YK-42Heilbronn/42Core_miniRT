/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_cylinder_wall.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 13:06:57 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/26 20:05:20 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"

double get_determinant(t_data* data)
{
	// determine detriminant = b2-4ac
	// data->camera.ray.norm_dir
	t_vec f;
	t_vec v;
	t_vec d;
	t_vec f_perpndr;
	t_vec d_perpndr;

	f = cy_wall->co_sc;
	v = get_object(data, 2)->axis;
	d = data->camera.ray.norm_dir;

	set_displacement_vector(data, cy_wall);
	f_perpndr = get_f_perpndr(&f, &v);
	d_perpndr = get_d_perpndr(&d, &v);

	double a = get_cy_quad_coeff_a(&d_perpndr);
	double b = get_cy_quad_coeff_b(&d_perpndr, &f_perpndr);
	double c = get_cy_quad_coeff_c(data, &f_perpndr);

	double delta = square(b) - (4*a*c);
	return (delta);
}

// step2:
int is_cy_intersected(t_data* data)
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


