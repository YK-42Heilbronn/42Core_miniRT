/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 17:20:07 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/28 15:06:18 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

//TODO: delete tests, scenes and bad_scenes before submission --> was added for test purposes

int main(int argc, char **argv)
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
    if (init_window(&data))
    {
        set_error(&data, "mlx initialisaiton has failed");
        report_error(&data);
        free_data(&data);
        return (1);
    }
    // setup_hooks(&data);
    // render(&data);
    // mlx_loop(data.mlx);
    // print_scene(&data);
    free_data(&data);
    return (0);
}
