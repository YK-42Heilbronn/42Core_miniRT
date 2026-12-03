/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_sphere_debug.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 03:58:06 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 08:53:40 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "intersection.h"
#include "minirt.h"
#include "test.h"

void	test_sp_direct(void)
{
	t_ray		ray;
	t_object	obj;
	double		hit;
	printf(BLUE "===== Manual Values ======\n" RESET);
	obj.pos.x = -30.0;
	obj.pos.y = 0.0;
	obj.pos.z = 100.0;
	obj.radius = 10.0; /* already halved */
	ray.origin.x = -50.0;
	ray.origin.y = 0.0;
	ray.origin.z = 20.0;
	ray.norm_dir.x = 0.2425;
	ray.norm_dir.y = 0.0;
	ray.norm_dir.z = 0.9701;
	hit = get_sphere_hit_distance(&ray, &obj);
	printf(BLUE "Direct sphere test: hit = %f\n" RESET, hit);
	/* Expected: ~72.48 */
}

int32_t	main(int argc, char *argv[])
{
	t_data	data;
	double		hit;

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
	printf(GREEN "===== Parser Values ======\n" RESET);
	set_window_params(&data, 800, 400);
	camera_basis_vecs(&data);
	view_params(&data);
	calculate_ray_direction_per_pixel(&data, 542, 200);
	hit = get_sphere_hit_distance(&(data.camera.ray), get_object_by_ind(&data, 0));
	printf(GREEN "Direct sphere test: hit = %f\n" RESET, hit);
	test_sp_direct();
	return (0);
}
