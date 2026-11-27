/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_plane.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 19:20:21 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/26 19:58:03 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <math.h>

#define EPSILON 1e-6
#define NO_HIT (-1.0)

static int approx_equal(double actual, double expected)
{
    return (fabs(actual - expected) < 1e-5);
}

static void run_plane_test(
    const char *name,
    t_data *data,
    t_vec cam_pos,
    t_vec ray_dir,
    t_vec plane_pos,
    t_vec plane_normal,
    double expected_t
)
{
    double result;

    data->cam_pos = cam_pos;
    data->camera.ray.norm_dir = ray_dir;

    data->objects[1].pos = plane_pos;
    data->objects[1].axis = plane_normal;

    result = is_pl_intersected(data);

    printf("%-35s -> ", name);

    if (expected_t == NO_HIT)
    {
        if (result == NO_HIT)
            printf("PASS (no hit)\n");
        else
            printf("FAIL: expected no hit, got %.9f\n", result);
    }
    else if (approx_equal(result, expected_t))
        printf("PASS (t = %.9f)\n", result);
    else
        printf("FAIL: expected %.9f, got %.9f\n", expected_t, result);
}

void test_plane_intersection(t_data *data)
{
    t_vec plane_pos = {0.0, -1.0, 0.0};
    t_vec plane_normal = {0.0, 1.0, 0.0};

    run_plane_test(
        "straight-down hit",
        data,
        (t_vec){0.0, 0.0, 0.0},
        (t_vec){0.0, -1.0, 0.0},
        plane_pos,
        plane_normal,
        1.0
    );

    run_plane_test(
        "ray pointing away",
        data,
        (t_vec){0.0, 0.0, 0.0},
        (t_vec){0.0, 1.0, 0.0},
        plane_pos,
        plane_normal,
        NO_HIT
    );

    run_plane_test(
        "parallel ray",
        data,
        (t_vec){0.0, 0.0, 0.0},
        (t_vec){1.0, 0.0, 0.0},
        plane_pos,
        plane_normal,
        NO_HIT
    );

    run_plane_test(
        "camera on plane",
        data,
        (t_vec){0.0, -1.0, 0.0},
        (t_vec){0.0, 1.0, 0.0},
        plane_pos,
        plane_normal,
        NO_HIT
    );

    run_plane_test(
        "oblique downward hit",
        data,
        (t_vec){0.0, 0.0, 0.0},
        (t_vec){0.0, -0.70710678, 0.70710678},
        plane_pos,
        plane_normal,
        1.41421356
    );

    run_plane_test(
        "negative denominator hit",
        data,
        (t_vec){0.0, 0.0, 0.0},
        (t_vec){0.0, -1.0, 0.0},
        plane_pos,
        plane_normal,
        1.0
    );
}

int main()
{
    t_data data;

    test_plane_intersection(&data);
}
