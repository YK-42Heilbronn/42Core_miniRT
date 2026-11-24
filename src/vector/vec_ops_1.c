/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_ops_1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 14:07:06 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/23 22:17:54 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "vector.h"


t_vec scale_vec(t_vec vec, double scale)
{
	t_vec scaled_v;
	
	scaled_v.x = vec.x * scale;
	scaled_v.y = vec.y * scale;
	scaled_v.z = vec.z * scale;
	return(scaled_v);
}

/*
vector addition result resultant of the multiple vectors
this resultant vector is the effect produced by given multiple vectors
*/
t_vec add_vecs(t_vec *vec_1, t_vec *vec_2)
{
	t_vec new_vec;

	new_vec.x = vec_1->x + vec_2->x;
	new_vec.y = vec_1->y + vec_2->y;
	new_vec.z = vec_1->z + vec_2->z;

	return (new_vec);
}

/*
vector substraction result the relative displacement between multiple vectors
which is also an effect produced by given multiple vectors
it measures the positional information(difference between one vector to another vector) among vectors
*/
t_vec sub_vecs(t_vec *vec_1, t_vec *vec_2)
{
	t_vec new_vec;

	new_vec.x = vec_1->x - vec_2->x;
	new_vec.y = vec_1->y - vec_2->y;
	new_vec.z = vec_1->z - vec_2->z;

	return (new_vec);
}

// Vector Multiplication
/*

dot product between 2 vectors tells the angle between given 2 vectors
====================================================

basis vectors = i  j  k
vector 1      = a1 b1 c1
vector 2      = a2 b2 c2
-----------------------------
vec_1 . vec_2 = ||vec_1||*||vec_2||*cos(angle)
vec_1 . vec_2 = a1*a2 + b1*b2 + c1*c2
||vec_1|| = vec_1 len
||vec_2|| = vec_2 len
cos(angle) = angle between vec_1 & vec_2

*/
double dot_product(t_vec *vec_1, t_vec *vec_2)
{
	double right_hand;
	double vec_1_len;
	double vec_2_len;
	double value;
	double angle;

	right_hand = (vec_1->x * vec_2->x)+
				 (vec_1->y * vec_2->y)+
				 (vec_1->z * vec_2->z);
	vec_1_len = get_vec_len(vec_1);
	vec_2_len = get_vec_len(vec_2);

	value = right_hand / (vec_1_len * vec_2_len);
	angle = acos(value) * (180.0 / M_PI);

	return (angle);
}

/*

cross product between 2 vectors result a 3rd vector,
perpendicular to given 2 vectors
====================================================

basis vectors = i  j  k
vector 1      = 1x 1y 1z
vector 2      = 2x 2y 2z
-----------------------------
coeff_x = ((1y*2z)-(1z*2y)) i
coeff_y = ((1x*2z)-(2x*1z)) j
coeff_z = ((1x*2y)-(2x*1y)) k

normal_vec = coeff_x.i - coeff_y.j + coeff_z.k

*/
t_vec cross_product(t_vec *vec_1, t_vec *vec_2)
{
	t_vec normal_vec;

	double coeff_x;
	double coeff_y;
	double coeff_z;

	coeff_x = (vec_1->y * vec_2->z) - (vec_1->z * vec_2->y);
	coeff_y = (vec_1->z * vec_2->x) - (vec_1->x * vec_2->z);
	coeff_z = (vec_1->x * vec_2->y) - (vec_1->y * vec_2->x);

	normal_vec.x = coeff_x;
	normal_vec.y = coeff_y;
	normal_vec.z = coeff_z;

	return (normal_vec);
}
