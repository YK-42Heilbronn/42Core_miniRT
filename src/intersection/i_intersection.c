/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_intersection.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:00:41 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 06:04:07 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"
#include "test.h"

// data->camera.ray.hit_distance = hit[0];
// ray(&(data->camera.ray));
// // hit_point = data->camera.ray.hit_point;
// lit = cast_shadow_ray(data, 0);
// // data->camera.ray.hit_point = hit_point;
// mlx_put_pixel(data->image, i, j, obj_final_color(data, 0, lit));
static void fill_pixel(t_data* data, int i, int j, int ind, double hit)
{
	int lit;

	lit  = 0;
	data->camera.ray.hit_distance = hit;
    // printf("sp hit: %10.9f\n", data->camera.ray.hit_distance);
	ray(&(data->camera.ray));
    // move this to pixel_final_color() function
	lit = cast_shadow_ray(data, ind);
	mlx_put_pixel(data->image, i, j, pixel_final_color(data, ind, lit));
}

static double   get_obj_hit(t_data *data, t_ray *ray, int idx)
{
    t_object    *obj;

    obj = get_object_by_ind(data, idx);
    if (obj->type == SPHERE)
        return (get_sphere_hit_distance(ray, obj));
    if (obj->type == PLANE)
        return (get_plane_hit_distance(ray, obj));
    if (obj->type == CYLINDER)
        return (get_cylinder_hit_distance(ray, obj));
    return (NO_HIT);
}

static void    fill_nearest_object_color(t_data *data, int* i, int* j, int* len)
{
    int     k;
    int     nearest;
    double  hit;
    double  nearest_hit;

    calculate_ray_dir_per_pixel(data, *i, *j);
    nearest = -1;
    nearest_hit = NO_HIT;
    k = 0;
    while (k < *len)
    {
        hit = get_obj_hit(data, &data->camera.ray, k);
        // printf("sp hit: %10.9f\n", hit);
        if (hit > EPSILON && (nearest == -1 || hit < nearest_hit))
        {
            nearest = k;
            nearest_hit = hit;
        }
        k++;
    }
    if (nearest != -1)
        fill_pixel(data, *i, *j, nearest, nearest_hit);
}

t_error ray_intersection(t_data *data)
{
	int i, j;
    int len;

	// === configure ray params
	if(setup_ray_generation(data) != RAY_DIRECT_SUCCESS)
        return (RAY_INTERSECTION_FAIL);
	// per pixel calculations
	j = 0;
	// next = get_object(data, 0);
    len = get_objects_len(&data->objects);
	while (j < data->mlx_window.heigth)
	{
		i = 0;
		while (i < data->mlx_window.width)
		{
			fill_nearest_object_color(data, &i, &j, &len);
			i++;
		}
		j++;
	}
    return (RAY_INTERSECTION_SUCCESS);
}

