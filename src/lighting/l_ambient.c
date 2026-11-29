/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_ambient.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 15:57:59 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/29 21:08:04 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "test.h"
#include "minirt.h"
# define T_AMB 0

/*
Light management:
	- spot brightness
	- hard shadows
	- ambient lighting (objects are never completely in the dark)
	- You must implement ambient and diffuse lighting
*/

t_color ambient_lighting(t_data* data, int o_type)
{
	// t_vec amb_c = (scale_vec(data->amb_color, 255.0));
	t_color color;
	t_object* obj;
	// int r, g, b, a;

	obj = get_object(data, o_type);
	color = vec_mul(&(data->amb_color), &(obj->color));
	color = scale_vec(color, data->amb_ratio);
	color = scale_vec(color, 255.0);
	if (TEST_LIGHT && T_AMB)
	{
		printf("amb: %10.9f\n", data->amb_ratio);
		printf("amb-set: %d\n", data->amb_set);
		print_vec(&(data->amb_color), "amb_color");
		print_vec(&(obj->color), "obj-color");
		print_vec(&color, "final-obj-amb-color");
	}

	// // to return rgba value
	// r = (int)color.x;
	// g = (int)color.y;
	// b = (int)color.z;
	// a = 255;
	// return (get_rgba(r, g, b, a));

	return (color);
}



