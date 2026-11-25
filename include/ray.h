/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 18:52:46 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/24 19:29:22 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAY_H
# define RAY_H
#include "vector.h"

typedef struct s_data t_data;

// r_ray.c
// void render_pixel();
void camera_basis_vecs(t_data *data);
void view_params(t_data *data);
void pixel_to_world(t_data *data, int r, int c);
void ray_direction(t_data *data);
// void ray_generation(t_data *data, int x, int y);

// r_data.c
double degrees_to_radians(double degrees);
void set_window_params(t_data *data, double w, double h);
void set_aspect_ratio(t_data *data);

#endif
