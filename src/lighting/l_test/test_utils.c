/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 17:00:45 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/29 17:01:48 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test.h"

void print_vec(t_vec* v, char* name)
{
    printf("=== %s ===\n", name);
    printf(RED "x: %.2f\ny: %.2f\nz: %.2f\n" RESET, v->x, v->y, v->z);
}

int valid_vec(t_vec* v, double x, double y, double z)
{
    if (v->x == x && v->y == y && v->z == z)
        return (1);
    return (0);
}

void	set_objects(t_data *data)
{
	t_object	*sphere;
	t_object	*plane;
	t_object	*cylinder;

	sphere = (t_object *)malloc(sizeof(t_object));
	sphere->type = 0;
	plane = (t_object *)malloc(sizeof(t_object));
	plane->type = 1;
	cylinder = (t_object *)malloc(sizeof(t_object));
	cylinder->type = 2;
	sphere->next = plane;
	plane->next = cylinder;
	cylinder->next = NULL;
	data->objects = sphere;
}
