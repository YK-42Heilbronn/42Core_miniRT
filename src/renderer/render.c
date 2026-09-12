/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 17:30:18 by ykonka            #+#    #+#             */
/*   Updated: 2026/09/12 17:41:23 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minirt.h"

void render_pixel(t_color pix_color_rgb)
{
	// mlx.draw(image, )
	void;
}

/*
camera forward vec - z
camera up vec 		- y
camera right vec   - x
*/
void ray_origin(t_vec *forward_vec)
{
	// camera position
	// camera orientation - in z direction
	// image resolution - WxH
	// fov - in angle
	// world up vector - (0, 1, 0)
	
	// normalized_f_vec = normalize_vec(forward_vec)
	// up_vec = cross_product(normalized_f_vec, world_up_vec);
	
	void;
}

void ray_direction()
{
	void;
}

void ray_construction()
{
	// origin = ray_origin();

	// direction = ray_direction();

	// ray = origin + direction * basis_vectors;
	void;
}
