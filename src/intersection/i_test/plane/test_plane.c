/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_plane.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 19:20:21 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/30 19:28:41 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <math.h>
#include "minirt.h"
#include "test.h"
#include "intersection.h"

#define EPSILON 1e-6
#define NO_HIT (-1.0)

static void test_int(const char *name, int actual, int expected)
{
    if (actual == expected)
        printf(GREEN "PASS: %s (actual: %d, expected: %d)\n" RESET, name, actual, expected);
    else
        printf(RED "FAIL: %s (actual: %d, expected: %d)\n" RESET, name, actual, expected);
}

static void test_double(const char *name, double actual, double expected)
{
    if (fabs(actual - expected) < EPSILON)
        printf(GREEN "PASS: %s (actual: %.9f, expected: %.9f)\n" RESET, name, actual, expected);
    else
        printf(RED "FAIL: %s (actual: %.9f, expected: %.9f)\n" RESET, name, actual, expected);
}

static void set_camera(t_data *data, double ox, double oy, double oz,
    double dx, double dy, double dz)
{
    data->cam_pos.x = ox;
    data->cam_pos.y = oy;
    data->cam_pos.z = oz;

    data->camera.ray.norm_dir.x = dx;
    data->camera.ray.norm_dir.y = dy;
    data->camera.ray.norm_dir.z = dz;
    data->camera.ray.origin = data->cam_pos;
}

static void set_plane(t_data *data, double px, double py, double pz,
    double ax, double ay, double az)
{
    t_object* pl;

    pl = data->objects->next;
    pl->pos.x = px;
    pl->pos.y = py;
    pl->pos.z = pz;

    pl->axis.x = ax;
    pl->axis.y = ay;
    pl->axis.z = az;
}

static void run_plane_tests(t_data *data)
{
    /* Plane at z = 5, normal (0, 0, 1).
       Camera at origin looking +z.
       Expected t = 5. */
    printf(BLUE "===== Plane is infront of the camera =====\n" RESET);
    set_camera(data, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);
    set_plane(data, 0.0, 0.0, 5.0, 0.0, 0.0, 1.0);

    test_int("plane ahead: intersected", is_pl_intersected(&(data->camera.ray), get_object(data, 1)), 1);
    test_double("plane ahead: hit distance", get_plane_hit_distance(&(data->camera.ray), get_object(data, 1)), 5.0);
    test_double("plane ahead: numerator", get_pl_numer(&(data->camera.ray), get_object(data, 1)), 5.0);
    test_double("plane ahead: denominator", get_pl_denom(&(data->camera.ray), get_object(data, 1)), 1.0);

    /* Plane at z = -5, normal (0, 0, 1).
       Camera at origin looking +z.
       Plane is behind camera.
       Expected no hit. */
    printf(BLUE "===== Plane is behind the camera =====\n" RESET);
    set_camera(data, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);
    set_plane(data, 0.0, 0.0, -5.0, 0.0, 0.0, 1.0);

    test_int("plane behind camera: intersected", is_pl_intersected(&(data->camera.ray), get_object(data, 1)), 1);
    test_double("plane behind camera: no hit distance", get_plane_hit_distance(&(data->camera.ray), get_object(data, 1)), -1.0);
    test_double("plane behind camera: numerator", get_pl_numer(&(data->camera.ray), get_object(data, 1)), -5.0);
    test_double("plane behind camera: denominator", get_pl_denom(&(data->camera.ray), get_object(data, 1)), 1.0);

    /* Ray parallel to plane.
       Plane normal (0, 1, 0), ray direction (0, 0, 1).
       Denominator = 0.
       Expected no intersection. */
    printf(BLUE "===== Ray parallel to plane =====\n" RESET);
    set_camera(data, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);
    set_plane(data, 0.0, 5.0, 0.0, 0.0, 1.0, 0.0);

    test_int("ray parallel to plane: not intersected", is_pl_intersected(&(data->camera.ray), get_object(data, 1)), 0);
    test_double("ray parallel to plane: no hit distance", get_plane_hit_distance(&(data->camera.ray), get_object(data, 1)), -1.0);
    test_double("ray parallel to plane: numerator", get_pl_numer(&(data->camera.ray), get_object(data, 1)), 5.0);
    test_double("ray parallel to plane: denominator", get_pl_denom(&(data->camera.ray), get_object(data, 1)), 0.0);

    /* Camera origin lies on the plane.
       Plane at origin, normal (0, 0, 1).
       Ray direction (0, 0, 1).
       Numerator = 0, denominator = 1.
       Expected t = 0. */
    printf(BLUE "===== Camera on plane: intersected =====\n" RESET);
    set_camera(data, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);
    set_plane(data, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);

    test_int("camera on plane: intersected", is_pl_intersected(&(data->camera.ray), get_object(data, 1)), 1);
    test_double("camera on plane: hit distance", get_plane_hit_distance(&(data->camera.ray), get_object(data, 1)), 0.0);
    test_double("camera on plane: numerator", get_pl_numer(&(data->camera.ray), get_object(data, 1)), 0.0);
    test_double("camera on plane: denominator", get_pl_denom(&(data->camera.ray), get_object(data, 1)), 1.0);

    /* Camera origin lies on the plane, but ray is parallel to it.
       Plane at origin, normal (0, 0, 1).
       Ray direction (1, 0, 0).
       Numerator = 0, denominator = 0.
       Expected no hit. */
    printf(BLUE "===== Camera on plane: ray parallel  =====\n" RESET);
    set_camera(data, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0);
    set_plane(data, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);

    test_int("camera on plane, ray parallel: not intersected", is_pl_intersected(&(data->camera.ray), get_object(data, 1)), 0);
    test_double("camera on plane, ray parallel: no hit distance", get_plane_hit_distance(&(data->camera.ray), get_object(data, 1)), -1.0);
    test_double("camera on plane, ray parallel: numerator", get_pl_numer(&(data->camera.ray), get_object(data, 1)), 0.0);
    test_double("camera on plane, ray parallel: denominator", get_pl_denom(&(data->camera.ray), get_object(data, 1)), 0.0);

    /* Diagonal ray toward plane.
       Plane at z = 5, normal (0, 0, 1).
       Camera at origin.
       Ray direction normalize(1, 0, 1).
       Expected t = 5. */
    printf(BLUE "===== Diagonal ray toward plane =====\n" RESET);
    set_camera(data, 0.0, 0.0, 0.0, 0.7071067811865476, 0.0, 0.7071067811865476);
    set_plane(data, 0.0, 0.0, 5.0, 0.0, 0.0, 1.0);

    test_int("diagonal ray toward plane: intersected", is_pl_intersected(&(data->camera.ray), get_object(data, 1)), 1);
    test_double("diagonal ray toward plane: hit distance", get_plane_hit_distance(&(data->camera.ray), get_object(data, 1)), 7.071067812);
    test_double("diagonal ray toward plane: numerator", get_pl_numer(&(data->camera.ray), get_object(data, 1)), 5.0);
    test_double("diagonal ray toward plane: denominator", get_pl_denom(&(data->camera.ray), get_object(data, 1)), 0.7071067811865476);

    /* Negative plane normal.
       Plane at z = 5, normal (0, 0, -1).
       Camera at origin looking +z.
       Expected t = 5.
       This tests that plane normal orientation does not change the hit distance. */
    printf(BLUE "===== Negative plane normal =====\n" RESET);
    set_camera(data, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);
    set_plane(data, 0.0, 0.0, 5.0, 0.0, 0.0, -1.0);

    test_int("negative plane normal: intersected", is_pl_intersected(&(data->camera.ray), get_object(data, 1)), 1);
    test_double("negative plane normal: hit distance", get_plane_hit_distance(&(data->camera.ray), get_object(data, 1)), 5.0);
    test_double("negative plane normal: numerator", get_pl_numer(&(data->camera.ray), get_object(data, 1)), -5.0);
    test_double("negative plane normal: denominator", get_pl_denom(&(data->camera.ray), get_object(data, 1)), -1.0);

    /* Non-normalized plane axis.
       Plane at z = 5, axis (0, 0, 2).
       Camera at origin looking +z.
       Expected t = 5.
       This test will fail unless the plane axis is normalized before use. */
    printf(BLUE "===== Non-normalized axis =====\n" RESET);
    set_camera(data, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0); // o, r_dir
    set_plane(data, 0.0, 0.0, 5.0, 0.0, 0.0, 2.0); // p, pl_normal

    test_int("non-normalized axis: intersected", is_pl_intersected(&(data->camera.ray), get_object(data, 1)), 1);
    test_double("non-normalized axis: hit distance", get_plane_hit_distance(&(data->camera.ray), get_object(data, 1)), 5.0);
    test_double("non-normalized axis: numerator", get_pl_numer(&(data->camera.ray), get_object(data, 1)), 10.0);
    test_double("non-normalized axis: denominator", get_pl_denom(&(data->camera.ray), get_object(data, 1)), 2.0);
}

int main(void)
{
    t_data data;

    set_window_params(&data, 800, 600);
    set_objects(&data);
    run_plane_tests(&data);

    return (0);
}
