/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_intersection.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:00:41 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/26 18:55:12 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"

// void ray_intersection(t_data *data, t_intersect* obj_inter)
// {
// 	double closest_t;
// 	double hit;
// 	t_object* next;
// 	int i, j;

// 	// ===== Multiple objects
// 	// next = data->objects;
// 	// while (next)
// 	// {
// 	// 	hit = is_intersected(data);
// 	// 	if (hit);
// 	// 		printf("color it\n");
// 	// 	next = next->next;
// 	// }


// 	// ===== Single object
// 	// === configure ray params
// 	camera_basis_vecs(&data);
//     view_params(&data);
// 	// per pixel calculations
// 	i = 0, j = 0;
// 	while (i < data->mlx_window.width)
// 	{
// 		while (j < data->mlx_window.heigth)
// 		{
// 			pixel_to_world(data, i, j);
// 			ray_direction(data);
// 			// === Object Construction
// 			next = get_object(data, 0);
// 			hit = is_sp_intersected(data);
// 			obj_inter->intersected = hit;
// 			if (hit)
// 			{
// 				mlx_put_pixel(data->image, i, j, 0xFF0000FF);         /* red */
// 			}
// 			j++;
// 		}
// 		i++;
// 	}
// }

void ray_intersection(t_data *data, t_intersect* obj_inter)
{
	// double closest_t;
	double hit;
	t_object* next;
	int i, j;

	// ===== Single object
	// per pixel calculations
	i = 0, j = 0;
	hit = 0.0;
	// printf("%0.2f, %0.2f\n", hit,  data->mlx_window.width);
	while (i < data->mlx_window.width)
	{
		// printf("%0.2f\n", hit);
		while (j < data->mlx_window.heigth)
		{
			// === Object Construction
			next = get_object(data, 0);
			hit = is_sp_intersected(data);
			obj_inter->intersected = hit;
			printf("%0.2f\n", hit);
			if (hit)
			{
				printf("0");
			}
			else
				printf("-");
			j++;
		}
		printf("\n");
		i++;
	}
	(void)next;
}
