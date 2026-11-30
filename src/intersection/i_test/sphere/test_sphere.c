/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_sphere.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:27:26 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/30 19:19:21 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"
#include "test.h"

static void	test_double(char *name, double actual, double expected)
{
	if (fabs(actual - expected) < 1e-5)
		printf(GREEN "test passed: %s\n" RESET, name);
	else
		printf(RED "test failed: %s & actual: %10.9f\n" RESET, name, actual);
}

static void	test_int(char *name, int actual, int expected)
{
	if (actual == expected)
		printf(GREEN "test passed: %s\n" RESET, name);
	else
		printf(RED "test failed: %s\n" RESET, name);
}

int	is_sp_hit(t_data *data)
{
	double	a;
	double	b;
	double	c;
	double	delta;
	double	t1;
	double	t2;

	a = get_sp_quad_coeff_a(&(data->camera.ray));
	b = get_sp_quad_coeff_b(&(data->camera.ray), get_object(data, 0));
	c = get_sp_quad_coeff_c(&(data->camera.ray), get_object(data, 0));
	delta = pow(b, 2.0) - 4 * a * c;
	if (delta < 0.0)
		return (0);
	t1 = (-b - sqrt(delta)) / (2 * a);
	t2 = (-b + sqrt(delta)) / (2 * a);
	if (t1 > 1e-6 || t2 > 1e-6)
		return (1);
	return (0);
}

void	test_sphere_coefficients(t_data *data)
{
	data->cam_pos.x = 0.0;
	data->cam_pos.y = 0.0;
	data->cam_pos.z = 0.0;
	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 1.0;

	data->objects[0].pos.x = 0.0;
	data->objects[0].pos.y = 0.0;
	data->objects[0].pos.z = 5.0;
	data->objects[0].radius = 1.0;
	data->camera.ray.origin = data->cam_pos;
	test_double("coefficient a", get_sp_quad_coeff_a(&(data->camera.ray)), 1.0);
	test_double("coefficient b", get_sp_quad_coeff_b(&(data->camera.ray), get_object(data, 0)), -10.0);
	test_double("coefficient c", get_sp_quad_coeff_c(&(data->camera.ray), get_object(data, 0)), 24.0);
	test_double("discriminant", get_sp_determinant(&(data->camera.ray), get_object(data, 0)), 4.0);
}

void	test_sphere_hit_cases(t_data *data)
{
	/* Ray directly at sphere: should hit */
	data->cam_pos.x = 0.0;
	data->cam_pos.y = 0.0;
	data->cam_pos.z = 0.0;
	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 1.0;

	data->objects[0].pos.x = 0.0;
	data->objects[0].pos.y = 0.0;
	data->objects[0].pos.z = 5.0;
	data->objects[0].radius = 1.0;
	data->camera.ray.origin = data->cam_pos;
	test_int("direct hit", is_sp_intersected(&(data->camera.ray), get_object(data, 0)), 1);
	test_double("nearest hit distance", get_sphere_hit_distance(&(data->camera.ray), get_object(data, 0)), 4.0);
	/* Ray parallel to sphere: should miss */
	data->camera.ray.norm_dir.x = 1.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 0.0;
	test_int("parallel miss", is_sp_intersected(&(data->camera.ray), get_object(data, 0)), 0);
	test_double("parallel miss distance", get_sphere_hit_distance(&(data->camera.ray), get_object(data, 0)), -1.0);
	/* Line intersects, but sphere is behind camera: no ray hit */
	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = -1.0;
	test_int("line intersects behind camera", is_sp_intersected(&(data->camera.ray), get_object(data, 0)), 1);
	test_int("no valid forward hit", is_sp_hit(data), 0);
	test_double("no valid forward hit distance", get_sphere_hit_distance(&(data->camera.ray), get_object(data, 0)),
		-1.0);
}

void	test_sphere_tangent(t_data *data)
{
	data->cam_pos.x = 0.0;
	data->cam_pos.y = 1.0;
	data->cam_pos.z = 0.0;
	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 1.0;

	data->objects[0].pos.x = 0.0;
	data->objects[0].pos.y = 0.0;
	data->objects[0].pos.z = 5.0;
	data->objects[0].radius = 1.0;
	data->camera.ray.origin = data->cam_pos;
	test_int("tangent hit", is_sp_intersected(&(data->camera.ray), get_object(data, 0)), 1);
	test_double("tangent discriminant", get_sp_determinant(&(data->camera.ray), get_object(data, 0)), 0.0);
	test_double("tangent distance", get_sphere_hit_distance(&(data->camera.ray), get_object(data, 0)), 5.0);
}

void	test_sphere_behind_camera(t_data *data)
{
	data->cam_pos.x = 0.0;
	data->cam_pos.y = 0.0;
	data->cam_pos.z = 0.0;
	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 1.0;

	data->objects[0].pos.x = 0.0;
	data->objects[0].pos.y = 0.0;
	data->objects[0].pos.z = -5.0;
	data->objects[0].radius = 1.0;
	data->camera.ray.origin = data->cam_pos;
	test_int("sphere behind camera: line intersects", is_sp_intersected(&(data->camera.ray), get_object(data, 0)),
		1);
	test_int("sphere behind camera: no ray hit", is_sp_hit(data), 0);
	test_double("sphere behind camera: no hit distance",
		get_sphere_hit_distance(&(data->camera.ray), get_object(data, 0)), -1.0);
}

void	test_camera_inside_sphere(t_data *data)
{
	data->cam_pos.x = 0.0;
	data->cam_pos.y = 0.0;
	data->cam_pos.z = 5.0;
	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 1.0;

	data->objects[0].pos.x = 0.0;
	data->objects[0].pos.y = 0.0;
	data->objects[0].pos.z = 5.0;
	data->objects[0].radius = 1.0;
	data->camera.ray.origin = data->cam_pos;
	test_int("camera inside sphere", is_sp_intersected(&(data->camera.ray), get_object(data, 0)), 1);
	test_double("camera inside sphere distance", get_sphere_hit_distance(&(data->camera.ray), get_object(data, 0)),
		1.0);
}

void	test_sphere_nan_safety(t_data *data)
{
	data->cam_pos.x = 0.0;
	data->cam_pos.y = 0.0;
	data->cam_pos.z = 0.0;
	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 0.0;

	data->objects[0].pos.x = 0.0;
	data->objects[0].pos.y = 0.0;
	data->objects[0].pos.z = 5.0;
	data->objects[0].radius = 1.0;
	data->camera.ray.origin = data->cam_pos;
	test_int("zero direction no hit", is_sp_intersected(&(data->camera.ray), get_object(data, 0)), 1);
	test_int("zero direction no hit, roots are 0", is_sp_hit(data), 0);
	test_double("zero direction no distance", get_sphere_hit_distance(&(data->camera.ray), get_object(data, 0)),
		-1.0);
}

void	test_sphere_functions(t_data *data)
{
	printf(BLUE "======= Sphere Coefficients ========\n" RESET);
	test_sphere_coefficients(data);
	printf(BLUE "======= Sphere Hit Cases ========\n" RESET);
	test_sphere_hit_cases(data);
	printf(BLUE "======= Sphere Tangent ========\n" RESET);
	test_sphere_tangent(data);
	printf(BLUE "======= Sphere Behind Camera ========\n" RESET);
	test_sphere_behind_camera(data);
	printf(BLUE "======= Sphere Inside ========\n" RESET);
	test_camera_inside_sphere(data);
	printf(BLUE "======= Sphere NAN Safety ========\n" RESET);
	test_sphere_nan_safety(data);
}

int	main(void)
{
	t_data	data;

	set_window_params(&data, 800, 600);
	set_objects(&data);

	test_sphere_functions(&data);

	// do not forget to clean objects
}
