/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_diffuse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 18:12:59 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/02 21:03:56 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minirt.h"
# include "test.h"
# include "intersection.h"

/*
a obj surface normal(n) is a displacement vector;
	- from obj center(C)
	- to hit point(P)

-----------------------------------------------------

diffuse light effect needs following component values
	- hit point(P)
	- object center(C)
	- surface normal(n)
	- object light c(o)
	- light position (L)
	- light brightness ratio (b)
	- light color(c(l))[can be set as all 255s]
	- diffuse factor(f(d))
formula:
	l = (L - P) / ||(L - P)||
	n = (P - C) / ||(P - C)||
	f(d) = max(0, n.l)
	C(d) = b . c(l)/255 . f(d) . c(o)
*/
// static t_vec get_sphere_normal(t_vec* hit_pt, t_vec* obj_cntr)
// {
// 	t_vec temp;
// 	t_vec normal;

// 	temp = sub_vecs(hit_pt, obj_cntr);
// 	normal = vec_div(&temp, get_vec_len(&temp));

// 	return (normal);
// }

static t_vec light_vec(t_vec* light_pos, t_vec* hit_pt)
{
	t_vec temp;
	t_vec light_v;

	temp = sub_vecs(light_pos, hit_pt);
	light_v = vec_div(&temp, get_vec_len(&temp));

	return (light_v);
}

static double diffuse_factor(t_vec* s_normal, t_vec* light_v)
{
	double dot;

	dot = dot_product(s_normal, light_v);

	return (fmax(0.0, dot));
}

// t_vec get_suf_normal()
// @REQUIRE: ray(data)
// C(d) = b . c(l)/255 . f(d) . c(o)
// madatory: c(l)/255 = (1, 1, 1)
// t_color diffuse_lighting(t_data* data, int o_type)
// {
// 	t_vec s_normal, light_v;
// 	t_vec hit_pt, obj_c, light_p;
// 	t_color color;
// 	t_object* obj;
// 	double df;
// 	// int r, g, b, a;

// 	obj = get_object(data, o_type);
// 	hit_pt = data->camera.ray.hit_point;
// 	obj_c = obj->pos;
// 	light_p = data->light_pos;

// 	s_normal = get_obj_normal(&(data->camera.ray), obj, data->camera.ray.hit_distance);

// 	light_v = light_vec(&light_p, &hit_pt);
// 	df = diffuse_factor(&s_normal, &light_v);

// 	color = scale_vec(scale_vec(obj->color, 255.0), data->light_ratio*df);

// 	if (TEST_LIGHT)
// 	{
// 		printf(GREEN "light ratio: %10.9f\n" RESET, data->light_ratio);
// 		print_vec(&(data->light_pos), GREEN "light pos" RESET);
// 		print_vec(&(hit_pt), BLUE "ray hit point" RESET);
// 		print_vec(&(data->light_color), "light color");
// 		print_vec(&obj->color, "obj color");
// 		print_vec(&s_normal, BLUE "sur normal" RESET);
// 		print_vec(&light_v, BLUE "light vector" RESET);
// 		printf(GREEN "df: %10.9f\n" RESET, df);
// 		print_vec(&color, "obj diffuse color");
// 	}

// 	// // to return rgba value
// 	// r = (int)color.x;
// 	// g = (int)color.y;
// 	// b = (int)color.z;
// 	// a = 255;

// 	// return (get_rgba(r, g, b, a));

// 	return (color);
// }

t_color diffuse_lighting(t_data* data, int ind)
{
	t_vec		s_normal;
	t_vec		light_v;
	t_vec		hit_pt;
	t_object	*obj;
	double		df;

	obj = get_object_by_ind(data, ind);
	hit_pt = data->camera.ray.hit_point;
	s_normal = get_obj_normal(&(data->camera.ray), obj,
			data->camera.ray.hit_distance);
	light_v = light_vec(&(data->light_pos), &hit_pt);
	df = diffuse_factor(&s_normal, &light_v);
	return (scale_vec(scale_vec(obj->color, 255.0),
			data->light_ratio * df));

	color = scale_vec(scale_vec(obj->color, 255.0), data->light_ratio*df);

	if (TEST_LIGHT)
	{
		printf(GREEN "light ratio: %10.9f\n" RESET, data->light_ratio);
		print_vec(&(data->light_pos), GREEN "light pos" RESET);
		print_vec(&(hit_pt), BLUE "ray hit point" RESET);
		print_vec(&(data->light_color), "light color");
		print_vec(&obj->color, "obj color");
		print_vec(&s_normal, BLUE "sur normal" RESET);
		print_vec(&light_v, BLUE "light vector" RESET);
		printf(GREEN "df: %10.9f\n" RESET, df);
		print_vec(&color, "obj diffuse color");
	}

	return (color);
}
