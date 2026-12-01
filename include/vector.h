/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 19:28:04 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/12/01 10:37:13 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VECTOR_H
# define VECTOR_H
# include <math.h>
# include <stdlib.h>

typedef enum e_error	t_error;

// possible types: [point(0), vector(1), color(2)[x->r, y->g, z->b]]
typedef struct s_vec
{
	double				x;
	double				y;
	double				z;
	int					type;
}						t_vec;

// v_ops.c
t_vec					scale_vec(t_vec vec, double scale);
t_vec					add_vecs(t_vec *vec_1, t_vec *vec_2);
t_vec					sub_vecs(t_vec *vec_1, t_vec *vec_2);
double					dot_product(t_vec *vec_1, t_vec *vec_2);
t_vec					cross_product(t_vec *vec_1, t_vec *vec_2);

// v_utils.c
t_vec					get_world_basis_vector(int axis);
double					get_vec_len(t_vec *vec);
t_error					normalize_vec(t_vec *vec);

// v_valid.c
t_vec					init_vec(void);
t_error					is_v_nan(t_vec *v);

#endif
