/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 18:52:46 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/12/03 00:27:13 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAY_H
# define RAY_H
# include "vector.h"

typedef struct s_data	t_data;
typedef struct s_ray	t_ray;

// r_ray.c
t_error					camera_basis_vecs(t_data *data);
t_error					view_params(t_data *data);
t_error					pixel_to_world(t_data *data, int c, int r);
t_error					ray_direction(t_data *data);
t_error					setup_ray_generation(t_data *data);
t_error					calculate_ray_dir_per_pixel(t_data *data, int r, int c);
t_error					ray(t_ray *ray);

// r_data.c
double					degrees_to_radians(double degrees);
t_error					set_window_params(t_data *data, double w, double h);
void					set_aspect_ratio(t_data *data);

#endif

