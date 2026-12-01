/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_cy_normals.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 04:21:15 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/01 04:28:05 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"
#include "test.h"

static t_vec   get_cy_top_normal(t_ray *ray, t_object *obj)
{
    t_vec   n;

    n = obj->axis;
    if (dot_product(&n, &ray->norm_dir) > 0.0)
        n = scale_vec(n, -1.0);
    return (n);
}

static t_vec   get_cy_bottom_normal(t_ray *ray, t_object *obj)
{
    t_vec   n;

    n = scale_vec(obj->axis, -1.0);
    if (dot_product(&n, &ray->norm_dir) > 0.0)
        n = scale_vec(n, -1.0);
    return (n);
}

static t_vec   get_cy_wall_normal(t_ray *ray, t_object *obj, double hit)
{
    t_vec   dir_vec, point, p_c, n;

    dir_vec = scale_vec(ray->norm_dir, hit);
    point = add_vecs(&ray->origin, &dir_vec);
    p_c = sub_vecs(&point, &obj->pos);
    n = get_cy_wall_f_perpndr(&p_c, &obj->axis);
    normalize_vec(&n);
    if (dot_product(&n, &ray->norm_dir) > 0.0)
        n = scale_vec(n, -1.0);
    return (n);
}

t_vec   get_cylinder_normal(t_ray *ray, t_object *obj, double hit)
{
    if (obj->surface == CY_WALL)
        return (get_cy_wall_normal(ray, obj, hit));
    if (obj->surface == CY_TOP)
        return (get_cy_top_normal(ray, obj));
    if (obj->surface == CY_BOTTOM)
        return (get_cy_bottom_normal(ray, obj));
    return ((t_vec){0.0, 0.0, 0.0, 1});
}
