/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_sphere_on_terminal.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 12:58:53 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 08:53:40 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "intersection.h"
#include "minirt.h"
#include "test.h"

#define WIDTH 100
#define HEIGHT 50

void ray_sphere_intersection_on_terminal(t_data *data)
{
	// double closest_t;
	double hit;
	t_object* next;
	int i, j;

	// ===== Single object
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
			calculate_ray_direction_per_pixel(data, i, j);
			hit = hit_distance_per_obj(&(data->camera.ray), next);
			if (hit > EPSILON)
			{
				printf(BLUE "0" RESET);
			}
			else
				printf("-");
			i++;
			printf(" ");
		}
		printf("\n");
		j++;
	}
}

int32_t	main(int argc, char *argv[])
{
	t_data	data;

	if (argc != 2)
	{
		write(2, "Error\nusage: ./miniRT <scene.rt>\n", 33);
		return (1);
	}
	ft_bzero(&data, sizeof(t_data));
	if (parsing_scene(argv[1], &data))
	{
		return (1);
	}
	set_window_params(&data, WIDTH, HEIGHT);
	camera_basis_vecs(&data);
	view_params(&data);
	ray_sphere_intersection_on_terminal(&data);
	return (0);
}
