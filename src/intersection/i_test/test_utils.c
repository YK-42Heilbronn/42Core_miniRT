/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 17:00:45 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/23 22:24:31 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test.h"

void print_vec(t_vec* v, char* name)
{
    printf("=== %s ===\n", name);
    printf("x: %.2f\ny: %.2f\nz: %.2f\n", v->x, v->y, v->z);
}

int valid_vec(t_vec* v, double x, double y, double z)
{
    if (v->x == x && v->y == y && v->z == z)
        return (1);
    return (0);
}

