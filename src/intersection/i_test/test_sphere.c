/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_sphere.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:27:26 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/26 15:18:56 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define GREEN "\x1b[32m"
#define BLUE "\x1b[34m"
#define RED "\x1b[31m"
#define RESET "\x1b[0m"
#include "minirt.h"
#include "intersection.h"

static void	test_double(char *name, double actual, double expected)
{
	if (fabs(actual - expected) < 1e-5)
		printf(GREEN "test passed: %s\n" RESET, name);
	else
		printf(RED "test failed: %s\n" RESET, name);
}

static void	test_int(char *name, int actual, int expected)
{
	if (actual == expected)
		printf(GREEN "test passed: %s\n" RESET, name);
	else
		printf(RED "test failed: %s\n" RESET, name);
}

void set_objects(t_data* data)
{
	t_object* sphere = (t_object*)malloc(sizeof(t_object));
	sphere->type = 0;
	t_object* plane = (t_object*)malloc(sizeof(t_object));
	plane->type = 1;
	t_object* cylinder = (t_object*)malloc(sizeof(t_object));
	cylinder->type = 2;
	sphere->next = plane;
	plane->next = cylinder;
	cylinder->next = NULL;
	data->objects = sphere;
}

void	test_sphere_coefficients(t_data *data)
{
	data->cam_pos.x = 0.0;
	data->cam_pos.y = 0.0;
	data->cam_pos.z = 0.0;

	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 1.0;

	set_objects(data);
	data->objects[0].pos.x = 0.0;
	data->objects[0].pos.y = 0.0;
	data->objects[0].pos.z = 5.0;
	data->objects[0].radius = 1.0;

	test_double("coefficient a",
		get_quad_coeff_a(data), 1.0);

	test_double("coefficient b",
		get_quad_coeff_b(data), -10.0);

	test_double("coefficient c",
		get_quad_coeff_c(data), 24.0);

	test_double("discriminant",
		get_determinant(data), 4.0);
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

	set_objects(data);
	data->objects[0].pos.x = 0.0;
	data->objects[0].pos.y = 0.0;
	data->objects[0].pos.z = 5.0;
	data->objects[0].radius = 1.0;

	test_int("direct hit",
		is_sp_intersected(data), 1);

	// test_double("nearest hit distance",
	// 	get_sphere_hit_distance(data), 4.0);

	/* Ray parallel to sphere: should miss */
	data->camera.ray.norm_dir.x = 1.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 0.0;

	test_int("parallel miss",
		is_sp_intersected(data), 0);

	// test_double("parallel miss distance",
	// 	get_sphere_hit_distance(data), -1.0);

	/* Ray away from sphere: should miss */
	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = -1.0;

	test_int("away miss",
		is_sp_intersected(data), 0);

	// test_double("away miss distance",
	// 	get_sphere_hit_distance(data), -1.0);
}


void	test_sphere_tangent(t_data *data)
{
	data->cam_pos.x = 0.0;
	data->cam_pos.y = 1.0;
	data->cam_pos.z = 0.0;

	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 1.0;

	set_objects(data);
	data->objects[0].pos.x = 0.0;
	data->objects[0].pos.y = 0.0;
	data->objects[0].pos.z = 5.0;
	data->objects[0].radius = 1.0;

	test_int("tangent hit",
		is_sp_intersected(data), 1);

	test_double("tangent discriminant",
		get_determinant(data), 0.0);

	// test_double("tangent distance",
	// 	get_sphere_hit_distance(data), 5.0);
}

void	test_sphere_behind_camera(t_data *data)
{
	data->cam_pos.x = 0.0;
	data->cam_pos.y = 0.0;
	data->cam_pos.z = 0.0;

	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 1.0;

	set_objects(data);
	data->objects[0].pos.x = 0.0;
	data->objects[0].pos.y = 0.0;
	data->objects[0].pos.z = -5.0;
	data->objects[0].radius = 1.0;

	test_int("sphere behind camera",
		is_sp_intersected(data), 0);

	// test_double("sphere behind camera distance",
	// 	get_sphere_hit_distance(data), -1.0);
}

void	test_camera_inside_sphere(t_data *data)
{
	data->cam_pos.x = 0.0;
	data->cam_pos.y = 0.0;
	data->cam_pos.z = 5.0;

	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 1.0;

	set_objects(data);
	data->objects[0].pos.x = 0.0;
	data->objects[0].pos.y = 0.0;
	data->objects[0].pos.z = 5.0;
	data->objects[0].radius = 1.0;

	test_int("camera inside sphere",
		is_sp_intersected(data), 1);

	// test_double("camera inside sphere distance",
	// 	get_sphere_hit_distance(data), 1.0);
}

void	test_sphere_nan_safety(t_data *data)
{
	data->cam_pos.x = 0.0;
	data->cam_pos.y = 0.0;
	data->cam_pos.z = 0.0;

	data->camera.ray.norm_dir.x = 0.0;
	data->camera.ray.norm_dir.y = 0.0;
	data->camera.ray.norm_dir.z = 0.0;

	set_objects(data);
	data->objects[0].pos.x = 0.0;
	data->objects[0].pos.y = 0.0;
	data->objects[0].pos.z = 5.0;
	data->objects[0].radius = 1.0;

	test_int("zero direction no hit",
		is_sp_intersected(data), 0);

	// test_double("zero direction no distance",
	// 	get_sphere_hit_distance(data), -1.0);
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

int main()
{
	t_data  data;
	set_window_params(&data, 800, 600);
	test_sphere_functions(&data);
}
