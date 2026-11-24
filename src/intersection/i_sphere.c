/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_sphere.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 17:19:20 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/24 18:36:30 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"

/*
f = o - c is the displacement vector pointing
from the sphere's center (c)
to the line's starting point (o)
*/
void set_displacement_vector(t_data *data, t_sphere *sphere)
{
	sphere->dis_vec.x = data->cam_pos.x - data->camera.ray.norm_dir.x;
	sphere->dis_vec.x = data->cam_pos.x - data->camera.ray.norm_dir.x;
	sphere->dis_vec.x = data->cam_pos.x - data->camera.ray.norm_dir.x;
}

// step1:
double get_quad_coeff_a(t_sphere *sphere)
{
	
}

double get_quad_coeff_b(t_sphere *sphere)
{
	
}

double get_quad_coeff_c(t_sphere *sphere)
{
	
}

// step2:
void is_intersected(t_sphere *sphere)
{
	
}

// step3:
void distances_from_cam()
{
	
}

void sphere(t_data *data)
{

	
}
