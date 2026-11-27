/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_cylinder_wall.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 13:06:57 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/27 20:19:39 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"

double	get_sp_determinant(t_data *data)
{
	t_vec	f;
	t_vec	v;
	t_vec	d;
	t_vec	f_perpndr;
	t_vec	d_perpndr;
	double	a;
	double	b;
	double	c;
	double	delta;

	// determine detriminant = b2-4ac
	// data->camera.ray.norm_dir
	f = cy_wall->co_sc;
	v = get_object(data, 2)->axis;
	d = data->camera.ray.norm_dir;
	set_displacement_vector(data, cy_wall);
	f_perpndr = get_f_perpndr(&f, &v);
	d_perpndr = get_d_perpndr(&d, &v);
	a = get_cy_quad_coeff_a(&d_perpndr);
	b = get_cy_quad_coeff_b(&d_perpndr, &f_perpndr);
	c = get_cy_quad_coeff_c(data, &f_perpndr);
	delta = square(b) - (4 * a * c);
	return (delta);
}

// step2:
int	is_cy_intersected(t_data *data)
{
	double	delta;

	delta = get_sp_determinant(data, sphere);
	if (delta >= 0)
		return (1);
	return (0);
}

// step3:
void	distances_from_cam(void)
{
	// t1 and t2:
}
