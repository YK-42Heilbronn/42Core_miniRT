/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_shadow.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 21:51:43 by ykonka            #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2026/11/30 23:03:51 by ileongar         ###   ########.fr       */
=======
/*   Updated: 2026/11/30 23:32:50 by ykonka           ###   ########.fr       */
>>>>>>> db96f39 (feat(refactorization): working on setting failure modes for each math function where possible)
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
	s_d_ray = sub_vecs(&(data->light_pos), &(data->shadow_ray.origin));
	d_light = get_vec_len(&s_d_ray);
	normalize_vec(&s_d_ray);
	data->shadow_ray.norm_dir = s_d_ray;

	return (d_light);
}

// @REQUIRE: ray(data);
int cast_shadow_ray(t_data* data, int hit_o_type)
{
	int i;
	double l_distance, hit;
	t_object* obj = 0;
	//int objs_len;

	l_distance = set_shadow_ray(data);
	// objs_len = get_objects_len(&(data->objects));
	i = 0;
<<<<<<< HEAD
	//printf("%d\n", objs_len);
	while (i < 3)
=======
	while (i < SIZE)
>>>>>>> db96f39 (feat(refactorization): working on setting failure modes for each math function where possible)
	{
		if (i != hit_o_type)
		{
			obj = get_object(data, i);
			hit = hit_distance_per_obj(&(data->shadow_ray), obj);
			if (hit > EPSILON && hit < l_distance)
			{
				return (0);
			}
		}
		i++;
	}
	(void)obj;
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
