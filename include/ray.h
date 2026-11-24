/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 18:52:46 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/24 15:41:47 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VECTOR_H
# define VECTOR_H
# include <math.h>
# include <stdlib.h>

typedef struct s_data t_data;

typedef struct s_vec
{
    double x;
    double y;
    double z;
}   t_vec;

// vec_ops_1.c
t_vec scale_vec(t_vec vec, double scale);
t_vec add_vecs(t_vec *vec_1, t_vec *vec_2);
t_vec sub_vecs(t_vec *vec_1, t_vec *vec_2);
double dot_product(t_vec *vec_1, t_vec *vec_2);
t_vec cross_product(t_vec *vec_1, t_vec *vec_2);


// vec_ops_2.c
t_vec get_world_basis_vector(int axis);
double get_vec_len(t_vec *vec);
void normalize_vec(t_vec *vec);

// render.c
// void render_pixel();
void camera_basis_vecs(t_data *data);
void view_params(t_data *data);
void pixel_to_world(t_data *data, int r, int c);
void ray_direction(t_data *data);
// void ray_generation(t_data *data, int x, int y);

// data.c
double degrees_to_radians(double degrees);
void set_window_params(t_data *data, double w, double h);
void set_aspect_ratio(t_data *data);

#endif
