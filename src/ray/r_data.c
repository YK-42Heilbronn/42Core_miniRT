/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   r_data.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 08:50:47 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 08:51:38 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minirt.h"
# include "test.h"

/*
x, y in (-1, 1)
sx: 0.00175, sy: -0.1744
x = col, y = row
One can make an copy of rows and cols, then call them when need to
avoid recomputing
*/
t_error pixel_to_world(t_data *data, int col, int row)
{
	// length in x direction
	double x = ((2.0 * col) + 1.0) / data->mlx_window.width;
	x -= 1.0;
	// length in y direction
	double y = ((2.0 * row) + 1.0) / data->mlx_window.heigth;
	y = 1.0 - y;

	data->camera.view.sx = x * tan(data->camera.view.theta_x);
	data->camera.view.sy = y * tan(data->camera.view.theta_y);

	if (TEST_RAY)
	{
		printf(GREEN "sx: %10.6f & sy: %10.6f\n" RESET,
			data->camera.view.sx,
			data->camera.view.sy);
	}
	if (isnan(data->camera.view.sx) ||
		isnan(data->camera.view.sy))
		return (VEC_OPS_FAIL);
	return (VEC_OPS_SUCCESS);
}

/*
the ray points to image plane
the direction is calculated by 2 points(origin, plane_center)
half_w = tan(fov_deg * M_PI / 180.0 / 2.0)
half_h = half_w * (HEIGHT / (double)WIDTH)
.............................................................
sx = (2.0 * (x + 0.5) / WIDTH  - 1.0) * half_w
sy = (1.0 - 2.0 * (y + 0.5) / HEIGHT) * half_h
.............................................................
ray.origin = O
ray.dir    = normalize(forward + sx * right + sy * up)
*/
t_error ray_direction(t_data *data)
{
	t_vec direction;
	t_vec scaled_right;
	t_vec scaled_up;

	scaled_right = scale_vec(data->camera.right, data->camera.view.sx);
	scaled_up = scale_vec(data->camera.up, data->camera.view.sy);
	direction = add_vecs(&scaled_right, &scaled_up);
	direction = add_vecs(&direction, &(data->camera.forward));
	normalize_vec(&direction);
	data->camera.ray.norm_dir = direction;

	if (TEST_RAY)
	{
		print_vec(&(data->camera.ray.norm_dir), "ray dir");
	}
	if (is_v_nan(&(data->camera.ray.norm_dir)) == VEC_NAN)
		return (VEC_OPS_FAIL);
	return (VEC_OPS_SUCCESS);
}
