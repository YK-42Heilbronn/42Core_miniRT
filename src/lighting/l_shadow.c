/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_shadow.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 21:51:43 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 17:43:25 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minirt.h"
# include "intersection.h"
# include "test.h"

/*
Shadowing:
	- the hit point becomes the shadow origin: O(shadow)
	- cast shadow ray
	- find if any object between light and hitpoint
	- if: yes
		+ ambient light only
	- else:
		+ ambient + diffuse light

Formula && Pseudocode:
	+ O(s) = P(hit point)
	+ d(s) = (L - P) / ||(L - P)||
	+ d(light) = ||(L - P)||
	+ for (every obj && obj != hit obj)
		  {
			  find t(hit distance);
		  }
	+ if:
		  0 < t < d(light): ambient only
	  else
		  ambient + diffuse

*/

// @TODO: to apply normal to s ray origin to avoid shadow acne
// O(shadow) = P + (epsilon*s_normal);
void set_s_ray_origin(t_data* data, t_object* obj)
{
	t_vec temp;
	t_vec s_normal;
	double offset_v;

	offset_v = 1e-2;
	s_normal = get_obj_normal(&(data->camera.ray), obj, data->camera.ray.hit_distance);
	temp = scale_vec(s_normal, offset_v);
	data->shadow_ray.origin = add_vecs(&(data->camera.ray.hit_point), &temp);
}

// @REQUIRE: must be invoked after the first object hit point
// both origin and direction vecs are set and determined,
// afterwards set to shadow ray dire vec of data struct element
double set_shadow_ray(t_data* data, t_object* obj)
{
	t_vec s_d_ray;
	double d_light;

	// set s ray origin
	set_s_ray_origin(data, obj);

	// calculate s ray unit direction
	s_d_ray = sub_vecs(&(data->light_pos),
						&(data->shadow_ray.origin));
	d_light = get_vec_len(&s_d_ray);
	normalize_vec(&s_d_ray);
	data->shadow_ray.norm_dir = s_d_ray;

	return (d_light);
}

// @REQUIRE: ray(data);
int cast_shadow_ray(t_data* data, int ind)
{
	int i, o_len;
	double l_distance, hit;
	t_object* obj;

	l_distance = set_shadow_ray(data, get_object_by_ind(data, ind));
	if (isnan(l_distance))
		return (1);

	i = 0;
	o_len = get_objects_len(&(data->objects));
	while (i < o_len)
	{
		if (i != ind)
		{
			obj = get_object_by_ind(data, i);
			hit = hit_distance_per_obj(&(data->shadow_ray), obj);
			if (hit > EPSILON && hit < l_distance)
			{
				return (0);
			}
		}
		i++;
	}
	return (1);
}
