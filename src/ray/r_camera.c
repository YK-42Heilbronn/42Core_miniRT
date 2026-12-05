/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   r_camera.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 08:44:53 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/05 21:34:44 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minirt.h"
# include "test.h"

/*
camera forward vec -> z-axis basis
camera up vec 	   -> y-axis basis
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
t_error camera_basis_vecs(t_data *data)
{
	// calculate the camera positional vectors
	t_vec forward = data->cam_dir;
	normalize_vec(&forward);
	t_vec ups[3];
	t_vec world_up;
	ups[0] = get_world_basis_vector(1);
	ups[1] = get_world_basis_vector(2);
	ups[2] = get_world_basis_vector(3);
	if (fabs(dot_product(&forward, &ups[1])) < 0.999)
		world_up = ups[1];
	else if (fabs(dot_product(&forward, &ups[0])) < 0.999)
		world_up = ups[0];
	else
		world_up = ups[2];
	// t_vec world_up = get_world_basis_vector(2);
	printf("%10.9f\n", dot_product(&forward, &world_up));
	t_vec right = cross_product(&world_up, &forward);
	normalize_vec(&right);
	t_vec up = cross_product(&forward, &right);
	if (TEST_RAY)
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
	if (is_v_nan(&(data->camera.forward)) != VEC_VALID ||
		is_v_nan(&(data->camera.right)) != VEC_VALID ||
		is_v_nan(&(data->camera.up)) != VEC_VALID)
		return (VEC_OPS_FAIL);
	return (VEC_OPS_SUCCESS);
}

/*
at given horizontal fov 70 degrees, WIDTH = 800, HEIGHT = 400
aspect: 2.00 & theta_x: 0.610865 & theta_y: 0.333473 in radians
...............................................................
a = tan(theta_x) / tan(theta_y)
a = WIDTH / HEIGTH
*/
// @TODO: window resizing management needs this function to be updated
t_error view_params(t_data *data)
{
	double hoz_fov_rad = degrees_to_radians(data->fov);
	set_aspect_ratio(data);
	data->camera.view.theta_x = hoz_fov_rad / 2.0;
	data->camera.view.theta_y = atan(tan(data->camera.view.theta_x) /
										data->camera.view.a);
	data->camera.ray.origin = data->cam_pos;

	if (TEST_RAY)
	{
		printf("aspect: %10.6f & theta_x: %10.6f & theta_y: %10.6f\n",
			data->camera.view.a,
			data->camera.view.theta_x,
			data->camera.view.theta_y);
	}
	if (isnan(data->camera.view.a) ||
		isnan(data->camera.view.theta_x) ||
		isnan(data->camera.view.theta_y))
		return (VEC_OPS_FAIL);
	return (VEC_OPS_SUCCESS);
}

