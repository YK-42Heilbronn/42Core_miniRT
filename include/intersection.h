/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersection.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:31:56 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/02 17:16:15 by yaminikonka      ###   ########.fr       */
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
t_object*		get_object(t_data *data, t_type type);
t_object* 		get_object_by_ind(t_data* data, int ind);
int				get_objects_len(t_object **head);
t_vec			get_displacement_vector(t_ray *ray, t_object *obj);
double			hit_distance_per_obj(t_ray *ray, t_object *obj);
// i_intersection.c
t_error			ray_intersection(t_data *data);

// i_sphere_utils.c
double			get_sp_quad_coeff_a(t_ray *ray);
double			get_sp_quad_coeff_b(t_ray *ray, t_object *obj);
double			get_sp_quad_coeff_c(t_ray *ray, t_object *obj);
// i_sphere.c
double			get_sp_determinant(t_ray *ray, t_object *obj);
int				is_sp_intersected(t_ray *ray, t_object *obj);
double			get_sphere_hit_distance(t_ray *ray, t_object *obj);

// i_plane_utils.c
// i_plane.c
double			get_pl_denom(t_ray *ray, t_object *obj);
double			get_pl_numer(t_ray *ray, t_object *obj);
int				is_pl_intersected(t_ray *ray, t_object *obj);
double			get_plane_hit_distance(t_ray *ray, t_object *obj);

// i_cylinder_wall_utils.c
t_vec			get_cy_wall_f_perpndr(t_vec *f, t_vec *v);
t_vec			get_cy_wall_d_perpndr(t_vec *d, t_vec *v);
double			get_cy_wall_quad_coeff_a(t_ray *ray, t_object *obj);
double			get_cy_wall_quad_coeff_b(t_ray *ray, t_object *obj);
double			get_cy_wall_quad_coeff_c(t_ray *ray, t_object *obj);
// i_cylinder_wall.c
double			get_cy_wall_determinant(t_ray *ray, t_object *obj);
int				is_cy_wall_intersected(t_ray *ray, t_object *obj);
double			get_cy_wall_hit_distance(t_ray *ray, t_object *obj);
double			clip_cy_wall(t_ray *ray, t_object *obj, double t1, double t2);
// i_cylinder_ends.c
int				is_cy_ends_intersected(t_ray *ray, t_object *obj);
double			clip_ends(t_ray *ray, t_object *obj, double hit, int side);
double			get_cy_ends_hit_distance(t_ray *ray, t_object *obj, int side);
// i_cylinder.c
double			get_cylinder_hit_distance(t_ray *ray, t_object *obj);
#endif
