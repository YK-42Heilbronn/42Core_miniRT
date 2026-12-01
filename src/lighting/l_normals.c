/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_normals.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 01:57:11 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/01 04:22:07 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"
#include "test.h"

t_vec   get_obj_normal(t_ray *ray, t_object *obj, double hit)
{
    t_vec   n;

    if (obj->type == SPHERE)
        n = get_sphere_normal(ray, obj, hit);
    else if (obj->type == PLANE)
        n = get_plane_normal(ray, obj, hit);
    else if (obj->type == CYLINDER)
        n = get_cylinder_normal(ray, obj, hit);
    else
        n = get_world_basis_vector(2);
    return (n);
}

t_vec   get_sphere_normal(t_ray *ray, t_object *obj, double hit)
{
    t_vec   dir_vec;
    t_vec   point;
    t_vec   n;

    dir_vec = scale_vec(ray->norm_dir, hit);
    point = add_vecs(&ray->origin, &dir_vec);
    n = sub_vecs(&point, &obj->pos);
    normalize_vec(&n);
    if (dot_product(&n, &ray->norm_dir) > 0.0)
        n = scale_vec(n, -1.0);
    return (n);
}

t_vec   get_plane_normal(t_ray *ray, t_object *obj, double hit)
{
    t_vec   n;
    (void)hit;

    n = obj->axis;
    if (dot_product(&n, &ray->norm_dir) > 0.0)
        n = scale_vec(n, -1.0);
    return (n);
}

// t_vec   get_cylinder_normal(t_ray *ray, t_object *obj, double hit)
// {
//     t_vec   dir_vec;
//     t_vec   point;
//     t_vec   p_c;
//     t_vec   n;

//     dir_vec = scale_vec(ray->norm_dir, hit);
//     point = add_vecs(&ray->origin, &dir_vec);
//     p_c = sub_vecs(&point, &obj->pos);
//     n = get_cy_wall_f_perpndr(&p_c, &obj->axis);
// 	normalize_vec(&n);
// 	if (dot_product(&n, &ray->norm_dir) > 0.0)
// 		n = scale_vec(n, -1.0);
// 	return (n);
// }
