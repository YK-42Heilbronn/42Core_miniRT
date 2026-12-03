/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_color.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:56:13 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 18:50:00 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minirt.h"
# include "intersection.h"
# include "test.h"

static int	clamp_channel(double v)
{
	if (isnan(v) || v < 0.0)
		return (0);
	if (v > 255.0)
		return (255);
	return ((int)v);
}

int pixel_final_color(t_data* data, int ind, int lit)
{
	t_color color;
	t_color amb;
	t_color difu;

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

	return (get_rgba(clamp_channel(color.x),
		clamp_channel(color.y),
		clamp_channel(color.z), 255));
}
