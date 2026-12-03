/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 17:20:07 by ileongar          #+#    #+#             */
/*   Updated: 2026/12/03 06:50:18 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"

//TODO: delete tests, scenes and bad_scenes before submission --> was added for test purposes

// int main(int argc, char **argv)
// {
//     t_data  data;
//     if (argc != 2)
//     {
//         write(2, "Error\nusage: ./miniRT <scene.rt>\n", 33);
//         return (1);
//     }
//     ft_bzero(&data, sizeof(t_data));
//     if (parsing_scene(argv[1], &data))
//         return (1);
//     if (init_window(&data))
//     {
//         set_error(&data, "mlx initialisaiton has failed");
//         report_error(&data);
//         free_data(&data);
//         return (1);
//     }
//     setup_hooks(&data);
//     render(&data);
//     mlx_loop(data.mlx);
//     print_scene(&data);
//     free_data(&data);
//     return (0);
// }

static int	fail_init(t_data *data)
{
	set_error(data, "MLX42 initialisation failed");
	report_error(data);
	free_data(data);
	return (1);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 2)
	{
		write(2, "Error\nusage: ./miniRT <scene.rt>\n", 33);
		return (1);
	}
	ft_bzero(&data, sizeof(t_data));
	if (parsing_scene(argv[1], &data))
		return (1);
	set_window_params(&data, (double)WIN_W, (double)WIN_H);
	if (init_window(&data))
		return (fail_init(&data));
	setup_hooks(&data);
	ray_intersection(&data);
	mlx_loop(data.mlx);
	mlx_terminate(data.mlx);
	free_data(&data);
	return (0);
}
