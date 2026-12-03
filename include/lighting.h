/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:44:47 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 16:15:01 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIGHTING_H
# define LIGHTING_H

typedef struct s_data	t_data;
typedef struct s_object	t_object;
typedef struct s_vec	t_vec;
typedef struct s_ray	t_ray;

// l_utils.c
int						get_rgba(int r, int g, int b, int a);
t_vec					vec_mul(t_vec *v1, t_vec *v2);
t_vec					vec_div(t_vec *v, double fractor);

// l_ambient.c
t_vec					ambient_lighting(t_data *data, int ind);

// l_diffuse.c
t_vec					diffuse_lighting(t_data *data, int ind);

// l_color.c
int						pixel_final_color(t_data *data, int ind, int lit);

// l_shadow.c
double					set_shadow_ray(t_data *data, t_object* obj);
int						cast_shadow_ray(t_data *data, int ind);

// l_normals.c
t_vec					get_obj_normal(t_ray *ray, t_object *obj, double hit);
t_vec					get_sphere_normal(t_ray *ray, t_object *obj,
							double hit);
t_vec					get_plane_normal(t_ray *ray, t_object *obj, double hit);
// l_cy_normals.c
t_vec					get_cylinder_normal(t_ray *ray, t_object *obj,
							double hit);

#endif
