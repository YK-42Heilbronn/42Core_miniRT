/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 17:05:59 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/22 19:48:33 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test.h"

/* 
(400, 300), center	≈ (−0.00, −0.00, 1.00)
(0, 0), top-left	≈ (0.62, 0.47, 0.63)
(799, 599), bottom-right	≈ (−0.62, −0.47, 0.63)
(0, 300), left edge middle	≈ (0.71, 0.00, 0.71)
*/
void test_ray_generation(t_data *data)
{
    // ray_origin(&data);
    t_vec* temp;
    temp = ray_generation(data, 400, 300);
    print_vec(temp, "at 400, 300");
    free(temp);
    temp = ray_generation(data, 0, 0);
    print_vec(temp, "at 0, 0");
    free(temp);
    temp = ray_generation(data, 799, 599);
    print_vec(temp, "at 799, 599");
    free(temp);
    temp = ray_generation(data, 0, 300);
    print_vec(temp, "at 0, 300");
    free(temp);
    
}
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

    test_ray_generation(&data);
    // free_data(&data);
}
