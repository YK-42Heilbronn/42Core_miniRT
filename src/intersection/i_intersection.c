/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_intersection.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:00:41 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/29 13:41:08 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"
#include "test.h"

void ray_intersection(t_data *data)
{
	// double closest_t;
	double hit;
	t_object* next;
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
	hit = -1.0;
	next = get_object(data, 0);
	while (j < data->mlx_window.heigth)
	{
		i = 0;
		while (i < data->mlx_window.width)
		{
			// === ray dir
			calculate_ray_dir_per_pixel(data, i, j, 0);
			// === Object Construction
			// printf("%d", is_sp_intersected(data));
			hit = get_sphere_hit_distance(data);
			// obj_inter->intersected = hit;
			// printf("%0.2f\n", hit);
			if (hit > EPSILON)
			{
				mlx_put_pixel(data->image, i, j, 0xFF0000FF);
			}
			i++;
		}
		j++;
	}
}

