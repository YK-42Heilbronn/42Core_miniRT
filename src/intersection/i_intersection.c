/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_intersection.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:00:41 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/29 22:26:41 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"
#include "test.h"

void fill_nearest_object_color(t_data* data, int i, int j)
{
	double hit[3];
	t_vec hit_point;
	int lit;

	hit[0] = -1.0; // sphere
	hit[1] = -1.0; // plane
	// hit[2] = -1.0;

	// === ray dir
	calculate_ray_dir_per_pixel(data, i, j, 0);
	// === Object Construction
	// printf("%d", is_sp_intersected(data));
	hit[0] = get_sphere_hit_distance(data);
	hit[1] = get_plane_hit_distance(data);
	// obj_inter->intersected = hit;
	// printf("%0.2f\n", hit);
	if (hit[0] != -1.0 && hit[1] != -1.0)
	{
		if (hit[0] < hit[1])
		{
			data->camera.ray.hit_distance = hit[0];
			ray(data);
			hit_point = data->camera.ray.hit_point;
			lit = cast_shadow_ray(data, 0);
			data->camera.ray.hit_point = hit_point;
			mlx_put_pixel(data->image, i, j, obj_final_color(data, 0, lit));
		}
		else
		{
			data->camera.ray.hit_distance = hit[1];
			ray(data);
			hit_point = data->camera.ray.hit_point;
			lit = cast_shadow_ray(data, 1);
			data->camera.ray.hit_point = hit_point;
			mlx_put_pixel(data->image, i, j, obj_final_color(data, 1, lit));
		}
	}
	else if (hit[0] != -1.0)
	{
		data->camera.ray.hit_distance = hit[0];
		ray(data);
		hit_point = data->camera.ray.hit_point;
		lit = cast_shadow_ray(data, 0);
		data->camera.ray.hit_point = hit_point;
		mlx_put_pixel(data->image, i, j, obj_final_color(data, 0, lit));
	}
	else if (hit[1] != -1.0)
	{
		data->camera.ray.hit_distance = hit[1];
		ray(data);
		hit_point = data->camera.ray.hit_point;
		lit = cast_shadow_ray(data, 1);
		data->camera.ray.hit_point = hit_point;
		mlx_put_pixel(data->image, i, j, obj_final_color(data, 1, lit));
	}
}

void ray_intersection(t_data *data)
{
	// double closest_t;

	// t_object* next;
	int i, j;

	// ===== Multiple objects
	// next = data->objects;
	// while (next)
	// {
	// 	hit = is_intersected(data);
	// 	if (hit);
	// 		printf("color it\n");
	// 	next = next->next;
	// }


	// ===== Single object
	// === configure ray params
	camera_basis_vecs(data);
    view_params(data);
	// per pixel calculations
	j = 0;
	// next = get_object(data, 0);
	while (j < data->mlx_window.heigth)
	{
		i = 0;
		while (i < data->mlx_window.width)
		{
			fill_nearest_object_color(data, i, j);
			i++;
		}
		j++;
	}
}

