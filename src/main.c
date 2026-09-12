/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 17:20:07 by ileongar          #+#    #+#             */
/*   Updated: 2026/09/12 14:37:31 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int main(int argc, char **argv)
{
    t_data  data;
    
    if (argc != 2)
    {
        error_message("usage: ./miniRT <scene.rt>");
        return (1);
    }
    ft_bzero(&data, sizeof(t_data));
    if (parse_scene(argv[1], &data))
        return (1);
    if (init_window(&data))
    {
        free_data(&data);
        error_message("MiniLibX initialisation failed\n");
        return (1);
    }
    setup_hooks(&data);
    render(&data);
    mlx_loop(data.mlx);
    // print_scene(&data);
    // free_data(&data);
    return (0);
}
