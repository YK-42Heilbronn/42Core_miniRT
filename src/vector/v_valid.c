/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   v_valid.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 09:10:39 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/01 10:27:46 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec	init_vec(void)
{
	t_vec	new_v;

	new_v.x = NAN;
	new_v.y = NAN;
	new_v.z = NAN;
	new_v.type = 1;
	return (new_v);
}

#include <math.h>

t_error is_v_nan(t_vec *v)
{
    if (isnan(v->x) || isnan(v->y) || isnan(v->z))
        return (VEC_NAN);
    return (VEC_VALID);
}
