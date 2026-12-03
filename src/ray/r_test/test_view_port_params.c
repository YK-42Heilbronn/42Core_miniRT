/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_view_port_params.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 10:33:54 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 08:53:40 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test.h"

int main(int argc, char* argv[])
{
    t_data  data;
	double w, h;

	w = 800;
	h = 400;

    if (argc != 2)
    {
        write(2, "Error\nusage: ./miniRT <scene.rt>\n", 33);
        return (1);
    }
    ft_bzero(&data, sizeof(t_data));
    if (parsing_scene(argv[1], &data))
	{
		return (1);
	}

	set_window_params(&data, w, h);
    camera_basis_vecs(&data);
    view_params(&data);

	printf(BLUE "=== View Port at 0,0, Left Top Corner ===\n" RESET);
	calculate_ray_direction_per_pixel(&data, 0, 0, 0);
	printf(BLUE "=== View Port at 799,0, Right Top Corner ===\n" RESET);
	calculate_ray_direction_per_pixel(&data, w,0, 0);
	printf(BLUE "=== View Port at 0,399, Left Bottom Corner ===\n" RESET);
	calculate_ray_direction_per_pixel(&data, 0,h, 0);
	printf(BLUE "=== View Port at 799,399, Right Bottom Corner ===\n" RESET);
	calculate_ray_direction_per_pixel(&data, w, h, 0);
	printf(BLUE "=== View Port at 399,199, Center Pointer ===\n" RESET);
	calculate_ray_direction_per_pixel(&data, w/2, h/2, 0);
}
