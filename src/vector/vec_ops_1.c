/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_ops_1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 14:07:06 by ykonka            #+#    #+#             */
/*   Updated: 2026/09/12 14:16:45 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "vector.h"

// t_vec* add_vecs(t_vec *vec_1, t_vec *vec_2)
// {
// 	t_vec *new_vec;

// 	new_vec = (t_vec*)malloc(sizeof(t_vec));

// 	new_vec->x = 
// }


/*

basis vectors = i  j  k
vector 1      = a1 b1 c1
vector 2      = a2 b2 c2
-----------------------------
coeff_x = ((b1*c2)-(c1*b2)) i
coeff_y = ((a1*c2)-(a2*c1)) j
coeff_z = ((a1*b2)-(a2*b1)) k

normal_vec = coeff_x.i + coeff_y.j + coeff_z.k
*/
t_vec* cross_product(t_vec *vec_1, t_vec *vec_2)
{
	t_vec *normal_vec;

	double coeff_x;
	double coeff_y;
	double coeff_z;

	normal_vec = (t_vec*)malloc(sizeof(t_vec));

	coeff_x = (vec_1->y*vec_2->z) - (vec_2->z*vec_2->y);
	coeff_y = (vec_1->x*vec_2->z) - (vec_2->z*vec_1->x);
	coeff_z = (vec_1->x*vec_2->y) - (vec_2->y*vec_1->x);

	normal_vec->x = coeff_x;
	normal_vec->y = coeff_y;
	normal_vec->z = coeff_z;

	return (normal_vec);
}

