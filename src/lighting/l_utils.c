/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   l_utils.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:43:18 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/29 21:04:57 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	get_rgba(int r, int g, int b, int a)
{
	return (r << 24 | g << 16 | b << 8 | a);
}

t_vec vec_mul(t_vec* v1, t_vec* v2)
{
	return ((t_vec){
		v1->x*v2->x,
		v1->y*v2->y,
		v1->z*v2->z,
		2
	});
}

t_vec vec_div(t_vec* v, double fractor)
{
	return ((t_vec){
		v->x / fractor,
		v->y / fractor,
		v->z / fractor,
		2
	});
}

// int get_final_color()
