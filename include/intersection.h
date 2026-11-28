/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersection.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:31:56 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/28 11:37:39 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INTERSECTION_H
# define INTERSECTION_H

# include "minirt.h"
# include "ray.h"

typedef struct s_intersect
{
	double		t;
	t_object	*object;
	int			intersected;
}				t_intersect;

// utils.c
double			snap_to_zero(double n);
t_object		*get_object(t_data *data, t_type type);
t_vec			get_displacement_vector(t_data *data);
// i_intersection.c
void			ray_intersection(t_data *data, t_intersect *obj_inter);

// i_sphere_utils.c
double			get_sp_quad_coeff_a(t_data *data);
double			get_sp_quad_coeff_b(t_data *data);
double			get_sp_quad_coeff_c(t_data *data);
// i_sphere.c
double			get_sp_determinant(t_data *data);
int				is_sp_intersected(t_data *data);
double			get_sphere_hit_distance(t_data *data);

// i_plane_utils.c
// i_plane.c
double			get_pl_denom(t_data *data);
double			get_pl_numer(t_data *data);
int				is_pl_intersected(t_data *data);
double			get_plane_hit_distance(t_data *data);

// i_cylinder_wall_utils.c
t_vec			get_f_perpndr(t_vec *f, t_vec *v);
t_vec			get_d_perpndr(t_vec *d, t_vec *v);
double			get_cy_quad_coeff_a(t_vec *d_perpndr);
double			get_cy_quad_coeff_b(t_vec *d_perpndr, t_vec *f_perpndr);
double			get_cy_quad_coeff_c(t_data *data, t_vec *f_perpndr);
// i_cylinder_wall.c
int				is_cy_intersected(t_data *data);

#endif
