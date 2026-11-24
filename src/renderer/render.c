/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 17:30:18 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/23 22:32:50 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minirt.h"
#include "test.h"

void render_pixel()
{
	// mlx.draw(image, )
}

/*
camera forward vec -> z-axis basis
camera up vec 		-> y-axis basis
camera right vec   -> x-axis basis
-----------------------------------
1. camera position
2. camera orientation - in z direction(world vector)
3. image resolution - WxH
4. fov - in angle
5. world up vector - (0, 1, 0)
...................................
6. normalized_f_vec = normalize_vec(forward_vec)
7. right_vec = cross_product(normalized_f_vec, world_up_vec);
8. up_vec = cross_product(f_vec, right);
...................................
9. ray direction

*/
void camera_basis_vecs(t_data *data)
{
	// calculate the camera positional vectors
	t_vec forward = data->cam_dir;
	normalize_vec(&forward);
	t_vec world_up = get_world_basis_vector(2);
	t_vec right = cross_product(&world_up, &forward);
	normalize_vec(&right);
	t_vec up = cross_product(&forward, &right);
	// --- test block ---
	if (TEST)
	{
		print_vec(&forward, "forward");
		printf("%d\n", valid_vec(&forward, 0.0, 0.0, 1.0));
		print_vec(&world_up, "world");
		printf("%d\n", valid_vec(&world_up, 0.0, 1.0, 0.0));
		print_vec(&right, "right");
		printf("%d\n", valid_vec(&right, 1.0, 0.0, 0.0));
		print_vec(&up, "up");
		printf("%d\n", valid_vec(&up, 0.0, 1.0, 0.0));
	}
	data->camera.forward = forward;
	data->camera.right = right;
	data->camera.up = up;
	// --- end of test block ---
}

void view_params(t_data *data)
{
	double fov_radian = (data->fov*M_PI) / 180.0;
	data->camera.view.a = WIDTH / (double)HEIGTH;
	data->camera.view.theta_y = fov_radian / 2.0;
	data->camera.view.theta_x = atan(data->camera.view.a * 
		tan(data->camera.view.theta_y));
	
	if (TEST)
	{
		printf("aspect: %0.2f & theta_x: %0.2f & theta_y: %0.2f\n",
			data->camera.view.a,
			data->camera.view.theta_x,
			data->camera.view.theta_y);
	}
}

// x, y in (-1, 1)
void pixel_to_world(t_data *data, int r, int c)
{
	// length in x direction
	double x = ((2.0 * r) + 1.0) / WIDTH;
	x -= 1.0;
	// length in y direction
	double y = ((2.0 * c) + 1.0) / HEIGTH;
	y = 1.0 - y;

	data->camera.view.sx = x * data->camera.view.theta_x;
	data->camera.view.sy = y * data->camera.view.theta_y;

	if (TEST)
	{
		printf("sx: %0.2f & sy: %0.2f\n",
			data->camera.view.sx,
			data->camera.view.sy);
	}
}

void ray_direction(t_data *data)
{
	t_vec direction;
	t_vec scaled_right;
	t_vec scaled_up;

	scaled_right = scale_vec(data->camera.right, data->camera.view.sx);
	scaled_up = scale_vec(data->camera.up, data->camera.view.sy);
	direction = add_vecs(&scaled_right, &scaled_up);
	direction = add_vecs(&direction, &(data->camera.forward));
	data->camera.ray.dir = direction;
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
// void ray_generation(t_data *data, int x, int y)
// {
// 	// origin = ray_origin();
// 	// data->ray.origin = get_world_basis_vector(0);

// 	// // calculate the camera positional vectors
// 	// t_vec* forward = &(data->cam_dir);
// 	// normalize_vec(forward);
// 	// t_vec* world_up = get_world_basis_vector(2);
// 	// t_vec* right = cross_product(forward, world_up);
// 	// normalize_vec(right);
// 	// t_vec* up = cross_product(forward, right);
// 	// free(world_up);

// 	// direction = ray_direction();

// 	// double aspect = WIDTH/HEIGHT;
// 	double sx = (2.0 * (x + 0.5) / WIDTH - 1.0) * data->camera.half_w;
// 	double sy = (1.0 - 2.0 * (y + 0.5) / HEIGHT) * data->camera.half_h;
// 	scale_vec(&(data->camera.right), sx);
// 	scale_vec(&(data->camera.up), sy);
// 	t_vec sxy = add_vecs(&(data->camera.right), &(data->camera.up));
// 	data->ray.dir = add_vecs(&sxy, &(data->camera.forward));

// 	// ray = origin + direction * basis_vectors;
// 	data->ray.ray = add_vecs(&(data->ray.origin), &(data->ray.dir));
// }

