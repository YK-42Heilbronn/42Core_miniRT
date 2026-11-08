/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_main.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlogin <mlogin@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 10:00:00 by mlogin            #+#    #+#             */
/*   Updated: 2026/09/10 10:00:00 by mlogin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** TEST PROGRAM - not part of the submission.
**
** Parses a scene and dumps what it got, with no MiniLibX anywhere. This is
** what lets the whole parser be tested, and leak-checked, before the
** rendering half exists or when it is broken.
**
**   ./parse_test scene.rt    -> prints the scene, exit 0
**   ./parse_test bad.rt      -> prints Error + message to stderr, exit 1
*/

#include <stdio.h>
#include "../include/minirt.h"

static void	print_vec(const char *label, t_vec3 v)
{
	printf("%s(%g, %g, %g)", label, v.x, v.y, v.z);
}

static void	print_rgb(t_color c)
{
	printf("rgb(%d, %d, %d)", (int)(c.x * 255.0 + 0.5),
		(int)(c.y * 255.0 + 0.5), (int)(c.z * 255.0 + 0.5));
}

static void	print_object(t_object *o)
{
	if (o->type == SPHERE)
	{
		printf("  sphere   ");
		print_vec("centre=", o->pos);
		printf(" r=%g ", o->radius);
	}
	else if (o->type == PLANE)
	{
		printf("  plane    ");
		print_vec("point=", o->pos);
		print_vec(" normal=", o->axis);
		printf(" ");
	}
	else
	{
		printf("  cylinder ");
		print_vec("centre=", o->pos);
		print_vec(" axis=", o->axis);
		printf(" r=%g h=%g ", o->radius, o->height);
	}
	print_rgb(o->color);
	printf("\n");
}

static void	print_scene(t_data *d)
{
	t_object	*o;

	printf("ambient  ratio=%g ", d->amb_ratio);
	print_rgb(d->amb_color);
	printf("\ncamera   ");
	print_vec("pos=", d->cam_pos);
	print_vec(" dir=", d->cam_dir);
	printf(" fov=%g\n", d->fov);
	printf("light    ");
	print_vec("pos=", d->light_pos);
	printf(" ratio=%g ", d->light_ratio);
	print_rgb(d->light_color);
	printf("\nobjects:\n");
	o = d->objects;
	while (o)
	{
		print_object(o);
		o = o->next;
	}
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 2)
	{
		write(2, "Error\nusage: ./parse_test <scene.rt>\n", 37);
		return (1);
	}
	ft_bzero(&data, sizeof(t_data));
	if (parse_scene(argv[1], &data))
		return (1);
	print_scene(&data);
	free_data(&data);
	return (0);
}
