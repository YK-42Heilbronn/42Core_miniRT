/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersection.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:31:56 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/26 15:00:32 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INTERSECTION_H
# define INTERSECTION_H

#include "minirt.h"
#include "ray.h"

typedef struct s_intersect
{
	double t;
	t_object* object;
	int intersected;
} t_intersect;

// i_intersection.c
void ray_intersection(t_data *data, t_intersect* obj_inter);

// utils.c
t_object* get_object(t_data* data, t_type type);
t_vec	get_displacement_vector(t_data* data);

// i_sphere_utils.c
double get_quad_coeff_a(t_data* data);
double get_quad_coeff_b(t_data* data);
double get_quad_coeff_c(t_data* data);

// i_sphere.c
int is_sp_intersected(t_data* data);
double get_determinant(t_data* data);

// i_cylinder_utils.c
t_vec get_f_perpndr(t_vec* f, t_vec* v);
t_vec get_d_perpndr(t_vec* d, t_vec* v);
double	get_cy_quad_coeff_a(t_vec* d_perpndr);
double	get_cy_quad_coeff_b(t_vec* d_perpndr, t_vec* f_perpndr);
double	get_cy_quad_coeff_c(t_data *data, t_vec* f_perpndr);

// i_cylinder_wall.c
int is_cy_intersected(t_data* data);

#endif
