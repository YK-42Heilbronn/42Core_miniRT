/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_utils.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:25:13 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/25 16:13:21 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"

t_object* get_object(t_data* data, t_type type)
{
	t_object *next = NULL;
	next = data->objects;
	while (next)
	{
		if (next->type == type)
			break;
		next = next->next;
	}
	return (next);
}

/*
f = o - c is the displacement vector pointing
from the sphere's center (c)
to the line's starting point (o)
*/
void	set_displacement_vector(t_data *data, t_sphere *cy_wall)
{
	cy_wall->co_sc.x = data->cam_pos.x - data->camera.ray.norm_dir.x;
	cy_wall->co_sc.y = data->cam_pos.y - data->camera.ray.norm_dir.y;
	cy_wall->co_sc.z = data->cam_pos.z - data->camera.ray.norm_dir.z;
}
