/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_cylinder.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 03:53:18 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/01 04:28:37 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"

double  get_cylinder_hit_distance(t_ray *ray, t_object *obj)
{
    double  t_wall, t_top, t_bottom;
    double  nearest;

    t_wall = get_cy_wall_hit_distance(ray, obj);
    t_top = get_cy_ends_hit_distance(ray, obj, 0);
    t_bottom = get_cy_ends_hit_distance(ray, obj, 1);

    nearest = NO_HIT;
    if (t_wall > EPSILON && (nearest == NO_HIT || t_wall < nearest))
    {
        nearest = t_wall;
        obj->surface = CY_WALL;
    }
    if (t_top > EPSILON && (nearest == NO_HIT || t_top < nearest))
    {
        nearest = t_top;
        obj->surface = CY_TOP;
    }
    if (t_bottom > EPSILON && (nearest == NO_HIT || t_bottom < nearest))
    {
        nearest = t_bottom;
        obj->surface = CY_BOTTOM;
    }
    return (nearest);
}
