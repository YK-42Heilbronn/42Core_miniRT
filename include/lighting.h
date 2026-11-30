/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:44:47 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/30 19:42:30 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# ifndef LIGHTING_H
# define LIGHTING_H

# include "minirt.h"

typedef struct s_data	t_data;

// l_utils.c
int get_rgba(int r, int g, int b, int a);
t_vec vec_mul(t_vec* v1, t_vec* v2);
t_vec vec_div(t_vec* v, double fractor);


// l_ambient.c
t_vec ambient_lighting(t_data* data, int o_type);

// l_diffuse.c
t_vec diffuse_lighting(t_data* data, int o_type);

// l_color.c
int obj_final_color(t_data* data, int o_type, int lit);

// l_shadow.c
double set_shadow_ray(t_data* data);
int cast_shadow_ray(t_data* data, int hit_obj);

# endif
