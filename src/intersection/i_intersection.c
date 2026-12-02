/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_intersection.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:00:41 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/02 17:07:03 by yaminikonka      ###   ########.fr       */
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
	ray(&(data->camera.ray));
    // move this to pixel_final_color() function
	lit = cast_shadow_ray(data, ind);
	mlx_put_pixel(data->image, i, j, pixel_final_color(data, ind, lit));
}

static double   get_obj_hit(t_data *data, t_ray *ray, int idx)
{
    t_object    *obj;

    obj = get_object(data, idx);
    if (idx == 0)
        return (get_sphere_hit_distance(ray, obj));
    if (idx == 1)
        return (get_plane_hit_distance(ray, obj));
    if (idx == 2)
        return (get_cylinder_hit_distance(ray, obj));
    return (NO_HIT);
}

void    fill_nearest_object_color(t_data *data, int i, int j)
{
    int     k;
    int     nearest;
    double  hit;
    double  nearest_hit;

    calculate_ray_dir_per_pixel(data, i, j);
    nearest = -1;
    nearest_hit = NO_HIT;
    k = 0;
    while (k < get_objects_len(&data->objects))
    {
        hit = get_obj_hit(data, &data->camera.ray, k);
        if (hit > EPSILON && (nearest == -1 || hit < nearest_hit))
        {
            nearest = k;
            nearest_hit = hit;
        }
        k++;
    }
    if (nearest != -1)
        fill_pixel(data, i, j, nearest, nearest_hit);
}

t_error ray_intersection(t_data *data)
{
	int i, j;

	// === configure ray params
	if(setup_ray_generation(data) != RAY_DIRECT_SUCCESS)
        return (RAY_INTERSECTION_FAIL);
	// per pixel calculations
	j = 0;
	// next = get_object(data, 0);
	while (j < data->mlx_window.heigth)
	{
		i = 0;
		while (i < data->mlx_window.width)
		{
			fill_nearest_object_color(data, i, j);
			i++;
		}
		j++;
	}
    return (RAY_INTERSECTION_SUCCESS);
}

