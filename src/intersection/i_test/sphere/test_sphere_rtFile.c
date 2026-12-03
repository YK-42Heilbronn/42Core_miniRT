/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_sphere_rtFile.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:32:09 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 08:53:40 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <math.h>
#include "minirt.h"
#include "intersection.h"
#include "test.h"

#define EPSILON 1e-6

/* Scene loaded by parsing_scene():
   A 0.2 255,255,255
   C -50,0,20 0,0,1 70
   L -40,0,30 0.7 255,255,255
   pl 0,0,0 0,1.0,0 255,0,225
   sp 0,0,20 20 255,0,0
   cy 50.0,0.0,20.6 0,0,1.0 14.2 21.42 10,0,255

   MiniRT sphere value 20 is the DIAMETER,
   so the sphere radius is 10.

   Camera:
   position = (-50, 0, 20)
   forward  = (0, 0, 1)
   right    = (1, 0, 0)
   up       = (0, 1, 0)

   The function signature is:
   calculate_ray_direction_per_pixel(data, row, col)

   Therefore:
   row = vertical pixel coordinate
   col = horizontal pixel coordinate
*/

static void test_int(const char *name, int actual, int expected)
{
    if (actual == expected)
        printf(GREEN "PASS: %s (actual: %d, expected: %d)\n" RESET,
            name, actual, expected);
    else
        printf(RED "FAIL: %s (actual: %d, expected: %d)\n" RESET,
            name, actual, expected);
}

// static void test_double(const char *name, double actual, double expected)
// {
//     if (fabs(actual - expected) < EPSILON)
//         printf(GREEN "PASS: %s (actual: %.9f, expected: %.9f)\n" RESET,
//             name, actual, expected);
//     else
//         printf(RED "FAIL: %s (actual: %.9f, expected: %.9f)\n" RESET,
//             name, actual, expected);
// }

static int has_sphere_hit(t_data *data)
{
    double hit;

    hit = get_sphere_hit_distance(&(data->camera.ray), get_object(data, 0));

    return (hit > EPSILON);
}

// static void print_pixel_ray(t_data *data, int row, int col)
// {
//     printf("pixel (row = %d, col = %d)\n", row, col);

//     printf("ray direction: %.9f %.9f %.9f\n",
//         data->camera.ray.norm_dir.x,
//         data->camera.ray.norm_dir.y,
//         data->camera.ray.norm_dir.z);

//     printf("sphere hit distance: %.9f\n",
//         get_sphere_hit_distance(data));
// }

static void run_pipeline_tests(t_data *data)
{
    int width;
    int height;
    int center_row;
    int center_col;

    width = data->mlx_window.width;
    height = data->mlx_window.heigth;

    center_row = height / 2;
    center_col = width / 2;

    // /* Center pixel.
    //    Camera is at (-50, 0, 20), looking along +z.
    //    Sphere center is (0, 0, 20), radius 10.
    //    The central ray remains at x = -50, so it misses the sphere. */
    // calculate_ray_direction_per_pixel(data, center_row, center_col);

    // print_pixel_ray(data, center_row, center_col);

    // test_int("center pixel: no sphere hit",
    //     has_sphere_hit(data), 0);

    // /* Left-edge pixel, middle row.
    //    This should generate a ray angled to the left.
    //    It should not hit the sphere. */
    // calculate_ray_direction_per_pixel(data, center_row, 0);

    // print_pixel_ray(data, center_row, 0);

    // test_int("left-edge pixel: no sphere hit",
    //     has_sphere_hit(data), 0);

    // /* Right-edge pixel, middle row.
    //    This should generate a ray angled to the right.
    //    It may hit the sphere, depending on FOV and aspect ratio. */
    // calculate_ray_direction_per_pixel(data, center_row, width - 1);

    // print_pixel_ray(data, center_row, width - 1);

    // printf("right-edge sphere hit: %d\n", has_sphere_hit(data));

    // /* Top-center pixel.
    //    This should generate a ray angled upward.
    //    It should not hit the sphere. */
    // calculate_ray_direction_per_pixel(data, 0, center_col);

    // print_pixel_ray(data, 0, center_col);

    // test_int("top-center pixel: no sphere hit",
    //     has_sphere_hit(data), 0);

    // /* Bottom-center pixel.
    //    This should generate a ray angled downward.
    //    It may hit the plane, but should not hit the sphere. */
    // calculate_ray_direction_per_pixel(data, height - 1, center_col);

    // print_pixel_ray(data, height - 1, center_col);

    // test_int("bottom-center pixel: no sphere hit",
    //     has_sphere_hit(data), 0);

    /* Scan middle row.
       This checks whether horizontal pixel offsets generate rightward rays.
       The sphere should appear on the right side of the image. */
    printf("middle row sphere hits:\n");

    int col;
    int row_hits;

    col = 0;
    row_hits = 0;

    while (col < width)
    {
        calculate_ray_direction_per_pixel(data, col, center_row);

        if (has_sphere_hit(data))
        {
            printf("hit at col = %d, t = %.9f\n",
                col, get_sphere_hit_distance(&(data->camera.ray), get_object(data, 0)));

            row_hits++;
        }

        col++;
    }

    printf("middle row hit count: %d\n", row_hits);

    test_int("middle row contains sphere hits",
        row_hits > 0, 1);

    /* Scan middle column.
       This checks whether vertical pixel offsets generate upward/downward rays.
       The sphere may or may not appear in this exact column. */
    printf("middle column sphere hits:\n");

    int row;
    int column_hits;

    row = 0;
    column_hits = 0;

    while (row < height)
    {
        calculate_ray_direction_per_pixel(data, center_col, row);

        if (has_sphere_hit(data))
        {
            // printf("hit at row = %d, t = %.9f\n",
            //     row, get_sphere_hit_distance(&(data->camera.ray), get_object(data, 0)));

            column_hits++;
        }

        row++;
    }

    printf("middle column hit count: %d\n", column_hits);
    test_int("middle column contains sphere hits",
        column_hits > 0, 1);

    /* Full-image scan.
       This checks the complete pipeline:
       parsing -> camera setup -> pixel-to-world -> ray direction -> intersection. */
    printf("full image sphere hits:\n");

    int total_hits;

    row = 0;
    total_hits = 0;

    while (row < height)
    {
        col = 0;

        while (col < width)
        {
            calculate_ray_direction_per_pixel(data, col, row);

            if (has_sphere_hit(data))
                total_hits++;

            col++;
        }

        row++;
    }

    printf("total sphere hits: %d\n", total_hits);

    test_int("full image contains sphere hits",
        total_hits > 0, 1);
}

int main(int argc, char *argv[])
{
    t_data data;

    if (argc != 2)
    {
        write(2, "Error\nusage: ./miniRT <scene.rt>\n", 33);
        return (1);
    }

    ft_bzero(&data, sizeof(t_data));

    if (parsing_scene(argv[1], &data))
        return (1);

    set_window_params(&data, 800, 400);
    camera_basis_vecs(&data);
    view_params(&data);

    run_pipeline_tests(&data);

    return (0);
}

