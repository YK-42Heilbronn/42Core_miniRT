/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 18:52:13 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/09/12 14:16:08 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vector.h"

t_vec* get_world_basis_vector(int axis)
{
	t_vec *basis_vec;

	basis_vec = (t_vec*)malloc(sizeof(t_vec));

	basis_vec->x = 0.0;
	basis_vec->y = 0.0;
	basis_vec->z = 0.0;

	if (axis == 1)
		basis_vec->x = 1.0;
	else if (axis == 2)
		basis_vec->y = 1.0;
	else if (axis == 3)
		basis_vec->z = 1.0;

	return (basis_vec);
}

double get_vec_len(t_vec *vec)
{
	double vec_len;
	double xx;
	double yy;
	double zz;

	xx = vec->x*vec->x;
	yy = vec->y*vec->y;
	zz = vec->z*vec->z;

	vec_len = sqrt(xx+yy+zz);

	return (vec_len);
}

void normalize_vec(t_vec *vec)
{
	double mod_of_vec;

	mod_of_vec = get_vec_len(vec);

	vec->x = vec->x/mod_of_vec;
	vec->y = vec->y/mod_of_vec;
	vec->z = vec->z/mod_of_vec;
}

