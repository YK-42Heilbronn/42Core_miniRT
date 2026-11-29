/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_right_edge_ray_dir.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:37:30 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/28 19:56:54 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"
#include "test.h"

int main(int argc, char* argv[])
{
    t_data  data;

    if (argc != 2)
    {
        write(2, "Error\nusage: ./miniRT <scene.rt>\n", 33);
        return (1);
    }
    ft_bzero(&data, sizeof(t_data));
    if (parsing_scene(argv[1], &data))
        return (1);

    set_window_params(&data, 800, 400);
    // camera_basis_vecs(&data);
	// view_params(&data);
	// printf("before");
    calculate_ray_dir_per_pixel(&data, 200, 799, 1);
	// printf("after");

    return (0);
}
