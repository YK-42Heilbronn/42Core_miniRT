/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 17:42:47 by ileongar          #+#    #+#             */
/*   Updated: 2026/12/03 06:51:51 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"

//TODO: rewrite hooks!!

// int key_hook(int keycode, t_data *data)
// {
//     if (keycode == KEY_ESC)
//         close_window(data);
//     return (0);
// }

// int expose_hook(t_data *data)
// {
//     mlx_put_image_to_window(data->mlx, data->window, data->image, 0, 0);
//     return (0);
// }

// void setup_hooks(t_data *data)
// {
//     mlx_hook(data->window, 2, 1L << 0, key_hook, data);
//     mlx_hook(data->window, 17, 0L, close_window, data);
//     mlx_hook(data->window, 12, 1L << 15, expose_hook, data);
// }

void	key_hook(mlx_key_data_t keydata, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	if (keydata.key == MLX_KEY_ESCAPE && keydata.action == MLX_PRESS)
		mlx_close_window(data->mlx);
}

void	resize_hook(int32_t width, int32_t height, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	if (width <= 0 || height <= 0)
		return ;
	set_window_params(data, (double)width, (double)height);
	if (data->image)
		mlx_delete_image(data->mlx, data->image);
	data->image = mlx_new_image(data->mlx, (uint32_t)width,
			(uint32_t)height);
	if (!data->image
		|| mlx_image_to_window(data->mlx, data->image, 0, 0) < 0)
	{
		mlx_close_window(data->mlx);
		return ;
	}
	ray_intersection(data);
}

void	setup_hooks(t_data *data)
{
	mlx_key_hook(data->mlx, &key_hook, data);
	mlx_close_hook(data->mlx, &close_window, data);
	mlx_resize_hook(data->mlx, &resize_hook, data);
}
