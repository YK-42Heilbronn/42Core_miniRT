/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   v_utils.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 18:52:13 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/12/01 10:36:34 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec get_world_basis_vector(int axis)
{
	t_vec basis_vec;

	basis_vec.x = 0.0;
	basis_vec.y = 0.0;
	basis_vec.z = 0.0;
	basis_vec.type = 1;

	if (axis == 1)
		basis_vec.x = 1.0;
	else if (axis == 2)
		basis_vec.y = 1.0;
	else if (axis == 3)
		basis_vec.z = 1.0;
	else
		basis_vec = init_vec();
	return (basis_vec);
}

double get_vec_len(t_vec *vec)
{
	double vec_len = NAN;
	double xx;
	double yy;
	double zz;

	if (is_v_nan(vec) == VEC_VALID)
	{
		xx = vec->x * vec->x;
		yy = vec->y * vec->y;
		zz = vec->z * vec->z;

		vec_len = sqrt(xx + yy + zz);
	}
	return (vec_len);
}

t_error normalize_vec(t_vec *vec)
{
    double length;

    if (vec == NULL || is_v_nan(vec) == VEC_NAN)
        return (VEC_NAN);

    length = get_vec_len(vec);

    if (length == 0.0)
    {
        *vec = init_vec();
        return (VEC_NAN);
    }

    vec->x = vec->x / length;
    vec->y = vec->y / length;
    vec->z = vec->z / length;

    return (VEC_VALID);
}

