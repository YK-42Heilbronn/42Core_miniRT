/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersection.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:31:56 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/25 16:13:37 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INTERSECTION_H
# define INTERSECTION_H

#include "minirt.h"
#include "ray.h"

typedef struct s_sphere
{
	double a;
	double b;
	double c;
	int intersected;
	t_vec co_sc;
} t_sphere;

typedef struct s_plane
{
	double denom;
	double numer;
	int intersected;
} t_plane;

typedef struct s_cylinder
{
	t_sphere curved_wall;
	t_plane cy_top;
	t_plane cy_bottom;
	double cuw_f_perpndr;
	double cuw_d_perpndr;
} t_cylinder;

typedef struct s_result_obj
{
	t_sphere result_sphere;
	t_plane result_plane;
	t_cylinder result_cylinder;
} t_result_obj;

// utils.c
t_object* get_object(t_data* data, t_type type);
void set_displacement_vector(t_data* data, t_sphere *sphere);

// i_sphere_utils.c
double get_quad_coeff_a(t_data* data, t_sphere* sphere);
double get_quad_coeff_b(t_data* data, t_sphere* sphere);
double get_quad_coeff_c(t_data* data, t_sphere* sphere);

// i_cylinder_utils.c
t_vec get_f_perpndr(t_vec* f, t_vec* v);
t_vec get_d_perpndr(t_vec* d, t_vec* v);
double	get_cy_quad_coeff_a(t_vec* d_perpndr);
double	get_cy_quad_coeff_b(t_vec* d_perpndr, t_vec* f_perpndr);
double	get_cy_quad_coeff_c(t_data *data, t_vec* f_perpndr);

// i_cylinder_wall.c
int is_cy_intersected(t_data* data, t_cylinder* cylinder);

#endif
