/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   r_ray.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 17:30:18 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 08:53:40 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minirt.h"
# include "test.h"

t_error	setup_ray_generation(t_data *data)
{
    if (camera_basis_vecs(data) != VEC_OPS_SUCCESS)
    {
		return (RAY_DIRECT_FAIL);
	}
    if (view_params(data) != VEC_OPS_SUCCESS)
    {
		return (RAY_DIRECT_FAIL);
	}
    return (RAY_DIRECT_SUCCESS);
}

t_error	calculate_ray_direction_per_pixel(t_data *data, int r, int c)
{
    if (pixel_to_world(data, r, c) != VEC_OPS_SUCCESS)
        return (RAY_DIRECT_FAIL);
    if (ray_direction(data) != VEC_OPS_SUCCESS)
        return (RAY_DIRECT_FAIL);
    return (RAY_DIRECT_SUCCESS);
}

// this is invoked only in the case of hit
t_error ray(t_ray* ray, double hit)
{
	t_vec dir_vec = init_vec();

	ray->hit_distance = hit;
	// if only hit_distance
	dir_vec = scale_vec(ray->norm_dir, ray->hit_distance);

	// ray = origin + direction * length;
	ray->hit_point = add_vecs(&(ray->origin), &(dir_vec));
	if (is_v_nan(&(ray->hit_point)) == VEC_NAN)
		return (RAY_HIT_FAIL);
	return (RAY_HIT_SUCCESS);
}

