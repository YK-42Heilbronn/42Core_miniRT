/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_shadow.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 21:51:43 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 00:42:40 by ykonka           ###   ########.fr       */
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
void set_s_ray_origin(t_data* data)
{
	data->shadow_ray.origin = data->camera.ray.hit_point;
}

// @REQUIRE: must be invoked after the first object hit point
double set_shadow_ray(t_data* data)
{
	t_vec s_d_ray;
	double d_light;

	// set s ray origin
	set_s_ray_origin(data);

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
	int i, len;
	double l_distance, hit;
	t_object* obj;
	//int objs_len;

	l_distance = set_shadow_ray(data);
	if (isnan(l_distance))
		return (1);
	// objs_len = get_objects_len(&(data->objects));
	i = 0;
	len = get_objects_len(&(data->objects));
	while (i < len)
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

// @REQUIRE: ray(data);
// int	cast_shadow_ray(t_data *data, t_object *hit_obj)
// {
// 	t_object	*obj;
// 	double		l_distance;
// 	double		hit;

// 	l_distance = set_shadow_ray(data);
// 	obj = data->objects;
// 	while (obj)
// 	{
// 		if (obj != hit_obj)
// 		{
// 			hit = hit_distance_per_obj(&(data->shadow_ray), obj);
// 			if (hit > EPSILON && hit < l_distance)
// 				return (0);
// 		}
// 		obj = obj->next;
// 	}
// 	return (1);
// }
