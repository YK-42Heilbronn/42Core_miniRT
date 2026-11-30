/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_color.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:56:13 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/30 19:57:36 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minirt.h"
# include "intersection.h"
# include "test.h"

int obj_final_color(t_data* data, int o_type, int lit)
{
	t_color color;
	t_color amb, difu;
	int r, g, b, a;

	if (lit)
	{
		amb = ambient_lighting(data, o_type);
		difu = diffuse_lighting(data, o_type);
		color = add_vecs(&amb, &difu);
	}
	else
	{
		color = ambient_lighting(data, o_type);
	}

	r = (int)color.x;
	g = (int)color.y;
	b = (int)color.z;
	a = 255;

	return (get_rgba(r, g, b, a));
}
