/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_color.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:56:13 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 06:08:26 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minirt.h"
# include "intersection.h"
# include "test.h"

int pixel_final_color(t_data* data, int ind, int lit)
{
	t_color color;
	t_color amb, difu;

	if (lit)
	{
		amb = ambient_lighting(data, ind);
		difu = diffuse_lighting(data, ind);
		color = add_vecs(&amb, &difu);
	}
	else
	{
		color = ambient_lighting(data, ind);
	}

	if (is_v_nan(&color) == VEC_NAN)
		return (get_rgba(0, 0, 0, 0));
	return (get_rgba((int)color.x,
					(int)color.y,
					(int)color.z,
					255));
}
