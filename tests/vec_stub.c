/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_stub.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 18:00:00 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 18:00:00 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** TEST PROGRAM - not part of the submission.
**
** validate_scene() calls normalize_vec(), which lives in Yamini's
** vec_ops_2.c. That is the ONLY symbol your parsing files need from
** outside themselves and libft, so this stub supplies it and the parser
** can be built and tested even when her half is missing or broken.
**
** run_tests.sh links her real file whenever it finds it and only falls
** back to this one when it cannot, so a stale stub cannot silently stand
** in for real code. The build banner says which was used.
**
** Note: this stub guards against a zero-length vector. Her version does
** not, so it would divide by zero on (0,0,0) - harmless today only
** because parsing_direction rejects the null vector before this is ever
** reached.
*/

#include "vector.h"

double	get_vec_len(t_vec *vec)
{
	return (sqrt(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z));
}

void	normalize_vec(t_vec *vec)
{
	double	len;

	len = get_vec_len(vec);
	if (len < 1e-6)
		return ;
	vec->x = vec->x / len;
	vec->y = vec->y / len;
	vec->z = vec->z / len;
}
