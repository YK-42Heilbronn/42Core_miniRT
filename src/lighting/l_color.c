/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_color.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:56:13 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/02 17:03:09 by yaminikonka      ###   ########.fr       */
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

	return (get_rgba((int)color.x,
					(int)color.y,
					(int)color.z,
					255));
}
