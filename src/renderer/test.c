/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 17:05:59 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/23 22:30:44 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test.h"

/*
(400, 300), center	≈ (−0.00, −0.00, 1.00)
(0, 0), top-left	≈ (0.62, 0.47, 0.63)
(799, 599), bottom-right	≈ (−0.62, −0.47, 0.63)
(0, 300), left edge middle	≈ (0.71, 0.00, 0.71)
*/
// void test_ray_generation(t_data *data)
// {
//     // ray_origin(&data);
//     ray_generation(data, 400, 300);
//     print_vec(&(data->camera.ray.ray), "at 400, 300");
//     ray_generation(data, 0, 0);
//     print_vec(&(data->camera.ray.ray), "at 0, 0");
//     ray_generation(data, 799, 599);
//     print_vec(&(data->camera.ray.ray), "at 799, 599");
//     ray_generation(data, 0, 300);
//     print_vec(&(data->camera.ray.ray), "at 0, 300");

// }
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
    camera_basis_vecs(&data);
    view_params(&data);
    // pixel_to_world(&data);
    // ray_direction(&data);
    // test_ray_generation(&data);
    // free_data(&data);
}
