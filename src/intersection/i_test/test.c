/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 17:05:59 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/26 14:45:35 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test.h"

void get_object_type(t_data *data)
{
	t_object *next;
	next = data->objects;
	while (next)
	{
		switch(next->type)
		{
			case 1:
				printf("obj type: PLANE\n");
				break;
			case 2:
				printf("obj type: CYLINDER\n");
				break;
			default:
				printf("obj type: SPHERE\n");
				break;
		}
		next = next->next;
	}
}

int main(int argc, char* argv[])
{
    t_data  data;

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

	get_object_type(&data);

}


#include "../../libs/MLX42/include/MLX42/MLX42.h"
#include "intersection.h"
#include "minirt.h"
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 100
#define HEIGHT 50

int32_t	main(int argc, char* argv[])
{
	t_data  data;
	t_intersect  obj_inter;

	// mlx_t		*mlx;
	// mlx_image_t	*image;
	// // int			i,j;

	// data.mlx_window.width = WIDTH;
	// data.mlx_window.heigth = HEIGHT;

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
	ray_intersection(&data, &obj_inter);
	// // ==================MLX Window=================
	// mlx = mlx_init(WIDTH, HEIGHT, "FRACTOL", true);
	// if (!mlx)
	// {
	// 	fprintf(stderr, "mlx_init failed\n");
	// 	return (EXIT_FAILURE);
	// }

	// image = mlx_new_image(mlx, WIDTH, HEIGHT);
	// if (!image)
	// {
	// 	mlx_terminate(mlx);
	// 	fprintf(stderr, "mlx_new_image failed\n");
	// 	return (EXIT_FAILURE);
	// }
	// data.mlx = mlx;
	// data.image = image;

	// // i = 0;
	// // while (i < 20)
	// // {
	// // 	mlx_put_pixel(image, 400 + i, 200, 0xFFFFFFFF); /* white */
	// // 	mlx_put_pixel(image, 10+i, 10, 0xFF0000FF);         /* red */
	// // 	mlx_put_pixel(image, 699 - i, 299, 0x00FF00FF); /* green */
	// // 	i++;
	// // }
	// ray_intersection(&data, &obj_inter);

	// if (mlx_image_to_window(mlx, image, 0, 0) < 0)
	// {
	// 	mlx_terminate(mlx);
	// 	fprintf(stderr, "mlx_image_to_window failed\n");
	// 	return (EXIT_FAILURE);
	// }

	// mlx_loop(mlx);
	// mlx_terminate(mlx);
	// // =================================================
	return (EXIT_SUCCESS);
}

