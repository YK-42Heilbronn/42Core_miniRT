/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 18:52:46 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/08 19:40:05 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VECTOR_H
# define VECTOR_H
# include <math.h>
# include <stdlib.h>

typedef struct s_vec
{
    double x;
    double y;
    double z;
}   t_vec;

// vec_ops_1.c
t_vec* get_world_basis_vector(int axis);
double get_vec_len(t_vec *vec);
void normalize_vec(t_vec *vec);


#endif
