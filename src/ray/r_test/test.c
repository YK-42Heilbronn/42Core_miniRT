/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 17:05:59 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/24 15:45:03 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test.h"

// ============== Camera Basis Vector
static void	test_camera_basis_vec(t_vec vec, t_vec expected, char *name)
{
	if (valid_vec(&vec, expected.x, expected.y, expected.z))
		printf(GREEN "test passed: %s\n" RESET, name);
	else
		printf(RED "test failed: %s\n" RESET, name);
}
void	test_camera_basis_vecs(t_data *data)
{
	t_vec	expected_forward;
	t_vec	expected_world_up;
	t_vec	expected_right;
	t_vec	expected_up;

    printf(BLUE "===== Camera Basis =====\n" RESET);

	data->cam_dir.x = 0.0;
	data->cam_dir.y = 0.0;
	data->cam_dir.z = 1.0;

	camera_basis_vecs(data);

	expected_forward.x = 0.0;
	expected_forward.y = 0.0;
	expected_forward.z = 1.0;

	expected_world_up.x = 0.0;
	expected_world_up.y = 1.0;
	expected_world_up.z = 0.0;

	expected_right.x = 1.0;
	expected_right.y = 0.0;
	expected_right.z = 0.0;

	expected_up.x = 0.0;
	expected_up.y = 1.0;
	expected_up.z = 0.0;

	test_camera_basis_vec(data->camera.forward, expected_forward, "forward");
	test_camera_basis_vec(data->camera.right, expected_right, "right");
	test_camera_basis_vec(data->camera.up, expected_up, "up");
}

// ============== View Params
static void test_double(char *name, double actual, double expected)
{
    if (fabs(actual - expected) < 1e-4)
        printf(GREEN "test passed: %s\n" RESET, name);
    else
        printf(RED "test failed: %s, actual: %.6f, expected: %.6f, diff: %.6f\n"
            RESET, name, actual, expected, actual - expected);
}

void	test_view_params_multiple(t_data *data)
{
    printf(BLUE "===== View Params =====\n" RESET);
	data->fov = 70.0;
    set_window_params(data, 800, 400);
	view_params(data);
	test_double("aspect ratio", data->camera.view.a, 2.0);
	test_double("theta_x", data->camera.view.theta_x, 0.610865);
	test_double("theta_y", data->camera.view.theta_y, 0.333473);

	data->fov = 90.0;
    set_window_params(data, 800, 600);
	view_params(data);
	test_double("aspect ratio", data->camera.view.a, 1.333333);
	test_double("theta_x", data->camera.view.theta_x, 0.785398);
	test_double("theta_y", data->camera.view.theta_y, 0.643501);

	data->fov = 60.0;
    set_window_params(data, 1920, 1080);
	view_params(data);
	test_double("aspect ratio", data->camera.view.a, 1.777778);
	test_double("theta_x", data->camera.view.theta_x, 0.523599);
	test_double("theta_y", data->camera.view.theta_y, 0.314159);

	data->fov = 45.0;
    set_window_params(data, 1000, 1000);
	view_params(data);
	test_double("aspect ratio", data->camera.view.a, 1.0);
	test_double("theta_x", data->camera.view.theta_x, 0.392699);
	test_double("theta_y", data->camera.view.theta_y, 0.392699);

}

// ============== Pixel to World
static void	test_pixel_world_coordinates(t_data *data, int x, int y,
	double sx, double sy)
{
	pixel_to_world(data, x, y);
	if (fabs(data->camera.view.sx - sx) < 1e-5 &&
		fabs(data->camera.view.sy - sy) < 1e-5)
		printf(GREEN "test passed: %d, %d\n" RESET, x, y);
	else
		printf(RED "test failed: %d, %d\n" RESET, x, y);
}
void	test_pixel_to_world(t_data *data)
{
    printf(BLUE "===== Pixel to World =====\n" RESET);
	test_pixel_world_coordinates(data, 0, 0,
		-0.699332, 0.349229);

	test_pixel_world_coordinates(data, 399, 199,
		-0.000875, 0.000875);

	test_pixel_world_coordinates(data, 400, 300,
		0.000875, -0.175927);

	test_pixel_world_coordinates(data, 799, 399,
		0.699332, -0.349229);

	test_pixel_world_coordinates(data, 200, 100,
		-0.349229, 0.174177);

	test_pixel_world_coordinates(data, 600, 200,
		0.350979, -0.000875);

	test_pixel_world_coordinates(data, 100, 350,
		-0.524280, -0.263453);

	test_pixel_world_coordinates(data, 700, 50,
		0.526031, 0.261703);
}

// ============== Ray Direction
static void	test_ray_direction(t_data *data, double sx, double sy,
	double ex, double ey, double ez, char *name)
{
	data->camera.view.sx = sx;
	data->camera.view.sy = sy;

	ray_direction(data);

	if (fabs(data->camera.ray.norm_dir.x - ex) < 1e-5 &&
		fabs(data->camera.ray.norm_dir.y - ey) < 1e-5 &&
		fabs(data->camera.ray.norm_dir.z - ez) < 1e-5)
		printf(GREEN "test passed: %s\n" RESET, name);
	else
		printf(RED "test failed: %s\n" RESET, name);
}
void	test_ray_directions(t_data *data)
{
    printf(BLUE "===== Ray Direction =====\n" RESET);
	test_ray_direction(data, 0.0, 0.0,
		0.0, 0.0, 1.0, "center ray");

	test_ray_direction(data, 1.0, 0.0,
		0.707107, 0.0, 0.707107, "right ray");

	test_ray_direction(data, -1.0, 0.0,
		-0.707107, 0.0, 0.707107, "left ray");

	test_ray_direction(data, 0.0, 1.0,
		0.0, 0.707107, 0.707107, "top ray");

	test_ray_direction(data, 0.0, -1.0,
		0.0, -0.707107, 0.707107, "bottom ray");

	test_ray_direction(data, 1.0, 1.0,
		0.577350, 0.577350, 0.577350, "top-right ray");

	test_ray_direction(data, -1.0, -1.0,
		-0.577350, -0.577350, 0.577350, "bottom-left ray");

	test_ray_direction(data, 0.5, -0.25,
		0.436436, -0.218218, 0.872872, "mixed ray");
}

void	test_camera_pipeline(t_data *data)
{
	data->fov = 70.0;
	data->mlx_window.width = 800;
	data->mlx_window.heigth = 400;
	data->cam_dir.x = 0.0;
	data->cam_dir.y = 0.0;
	data->cam_dir.z = 1.0;

    printf(BLUE "===== Camera Pipeline =====\n" RESET);
	camera_basis_vecs(data);
	view_params(data);

	test_ray_direction(data, 0.0, 0.0,
		0.0, 0.0, 1.0, "center ray");

	test_ray_direction(data, 0.700208, 0.346736,
		0.551753, 0.273222, 0.787984, "top-right edge ray");

	test_ray_direction(data, -0.700208, -0.346736,
		-0.551753, -0.273222, 0.787984, "bottom-left edge ray");
}

int main(int argc, char* argv[])
{
    t_data  data;

    set_window_params(&data, 800, 400);
    if (argc != 2)
    {
        write(2, "Error\nusage: ./miniRT <scene.rt>\n", 33);
        return (1);
    }
    ft_bzero(&data, sizeof(t_data));
    if (parsing_scene(argv[1], &data))
        return (1);

    camera_basis_vecs(&data);
    test_camera_basis_vecs(&data);

    // view_params(&data);
    // viewparams are set multiple times inside
    test_view_params_multiple(&data);

    // reset data window & camera params
    data.fov = 70.0;
    set_window_params(&data, 800, 400);
    view_params(&data);

    // viewparams are set inside function
    test_pixel_to_world(&data);

    // no need of viewparams setup
    test_ray_directions(&data);

    // no need of viewparams setup
    test_camera_pipeline(&data);
    // ray_direction(&data);
    // test_ray_generation(&data);
    // free_data(&data);
}
