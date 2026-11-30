/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_shadow.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 21:51:43 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/30 15:08:54 by yaminikonka      ###   ########.fr       */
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

Formula + Pseudocode:
	+ O(s) = (L - P) / ||(L - P)||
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

// @REQUIRE: must be invoked after the first object hit point
static t_vec shadow_ray(t_data* data)
{
	t_vec s_ray;

	// O = L - P
	s_ray = sub_vecs(&(data->light_pos), &(data->camera.ray.hit_point));

	return (s_ray);
}

static double get_hit_to_light_distance(t_data* data)
{
	t_vec s_ray;

	s_ray = shadow_ray(data);
	return (get_vec_len(&s_ray));
}

// @REQUIRE: ray(data);
int cast_shadow_ray(t_data* data, int hit_obj)
{
	int i, lit;
	double l_distance;
	t_object* obj;

	l_distance = get_hit_to_distance(data);
	i = 0;
	lit = 0;
	while (i < 3)
	{
		if (i != hit_obj)
		{
			obj = get_object(data, i);
			hit = hit_distance_obj(data, i);
			if (hit != -1.0)
			{
				lit = 1;
			}
		}
		i++;
	}
	return (lit);
}
