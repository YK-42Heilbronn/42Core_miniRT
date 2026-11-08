/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_stub.c                                         :+:      :+:    :+:   */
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
** validate.c calls vec_norm(), which lives in src/math/vec_ops.c - the one
** symbol the 12 parsing files need from outside themselves. This stub
** supplies it so the parser can be built and tested on its own, before
** src/math/ exists or while it is broken.
**
** The body is copied verbatim from src/math/vec_ops.c. run_tests.sh links
** the real file whenever it is present and only falls back to this one when
** it is not, so a drifting copy cannot silently pass the tests.
*/

#include "../include/minirt.h"

static t_vec3	stub_scale(t_vec3 v, double k)
{
	t_vec3	r;

	r.x = v.x * k;
	r.y = v.y * k;
	r.z = v.z * k;
	return (r);
}

double	vec_len(t_vec3 v)
{
	return (sqrt(v.x * v.x + v.y * v.y + v.z * v.z));
}

t_vec3	vec_norm(t_vec3 v)
{
	double	len;

	len = vec_len(v);
	if (len < EPSILON)
		return (v);
	return (stub_scale(v, 1.0 / len));
}
