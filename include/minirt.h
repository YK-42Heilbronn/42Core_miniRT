/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 17:14:10 by ileongar          #+#    #+#             */
/*   Updated: 2026/10/27 19:33:23 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include <errno.h>
# include <fcntl.h>
# include <math.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include "libft.h"
# include "vector.h"

#define EPSILON 1e-6

typedef t_vec t_color;

typedef enum e_type
{
    SPHERE,
    PLANE,
    CYLINDER
}   t_type;

typedef struct s_object
{
    t_type              type;
    t_vec               pos;
    t_vec               axis;
    double              radius;
    double              height;
    t_color             color;
    struct  s_object    *next;
}   t_object;

typedef struct s_data
{
    t_color             amb_color;
    double              amb_ratio;
    t_vec               cam_pos;
    t_vec               cam_dir;
    double              fov;
    t_vec               light_pos;
    double              light_ratio;
    t_color             light_color;
    t_object            *objects;
    int                 amb_set;
    int                 cam_set;
    int                 light_set;
    char                *error_message;
    int                 error_line;
    void                *mlx;
    void                *window;
    void                *image;
    char                *addr;
    int                 bpp;
    int                 line_len;
    int                 endian;
}   t_data;

/* main.c */

/* parsing */

#endif