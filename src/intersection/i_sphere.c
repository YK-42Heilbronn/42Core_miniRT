/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_sphere.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 17:19:20 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/24 19:35:54 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"
// #include "ray.h"
// #include "vector.h"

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
double get_quad_coeff_a(t_data *data, t_sphere *sphere)
{
	// dot product of ray_dir to itself
	return (data->camera.ray.norm_dir, data->camera.ray.norm_dir);
}

double get_quad_coeff_b(t_data *data, t_sphere *sphere)
{
	// 2. l.d
	set_displacement_vector(data, sphere);
	t_vec l = sphere->dis_vec;
	t_vec d = data->camera.ray.norm_dir;
	return (2*(dot_product(&l, &d)));
}

t_object* get_object(t_data *data, e_type type)
{
	t_object *next = NULL;
	next = data->objects;
	while (next)
	{
		if (next->type == type)
			break;
		next = next->next;
	}
	return (next);
}
double get_quad_coeff_c(t_data *data, t_sphere *sphere)
{
	// l2-r2
	set_displacement_vector(data, sphere);
	t_vec l = sphere->dis_vec;
	double dot_l_sqr = dot_product(&l, &l);
	t_object obj = get_object(data, 0);
	return (dot_l_sqr - square(obj->radius)); 
}

double get_determinant(t_data* data, )
// step2:
int is_intersected(t_data *data, t_sphere *sphere)
{
	// determine detriminant = b2-4ac
	double a = get_quad_coeff_a(data, sphere);
	double b = get_quad_coeff_b(data, sphere);
	double c = get_quad_coeff_c(data, sphere);

	double delta = square(b) - (4*a*c);
	if (delta >= 0)
		return (1);
	return (0);
}

// step3:
void distances_from_cam()
{
	// t1 and t2: 
}

void sphere(t_data *data)
{

	
}
