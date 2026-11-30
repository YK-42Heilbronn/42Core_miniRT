/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 17:14:10 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/30 15:19:46 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include <errno.h>
# include <fcntl.h>
# include <math.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <unistd.h>
# include "libft.h"
# include "vector.h"
# include "ray.h"
# include "lighting.h"
// leongar mac path
// #include "../mlx/mlx.h"
# include "../../libs/MLX42/include/MLX42/MLX42.h"

# define EPSILON 1e-6
# define BUFFER_SIZE 4096

# define FOV_MIN 0.0
# define FOV_MAX 180.0

# define WIN_W 800
# define WIN_H 600
# define NO_HIT (-1.0)

# ifdef __APPLE__
#  define KEY_ESC 53
# else
#  define KEY_ESC 65307
# endif

# define TEST 0
# define TEST_RAY 0
# define TEST_INTER_SP 0
# define TEST_INTER_PL 0
# define TEST_INTER_CY 0
# define TEST_LIGHT 0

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

typedef struct s_view
{
    double theta_x;
    double theta_y;
    double sx;
    double sy;
    double a;
} t_view;

// ray is an line in 3D
// type = [camera(0), shadow(1)]
typedef struct s_ray
{
	t_vec	origin;
	t_vec	norm_dir;
    t_vec   hit_point;
    double  hit_distance;
    int type;
}	t_ray;

typedef struct s_camera
{
    t_vec	forward;
    t_vec	right;
    t_vec	up;
    t_view  view;
    t_ray   ray;
} t_camera;

// width = number of rows
// height = number of columns
typedef struct s_window
{
    double width;
    double heigth;
} t_window;

typedef struct s_data
{
    t_color             amb_color;
    double              amb_ratio;
    int                 amb_set;
    t_vec               cam_pos;
    t_vec               cam_dir;
    int                 cam_set;
    double              fov;
    t_vec               light_pos;
    double              light_ratio;
    t_color             light_color;
    int                 light_set;
    t_object            *objects;
    char                *error_message;
    int                 error_line;
    void                *mlx;
    void                *window;
    void                *image;
    char                *addr;
    int                 bpp;
    int                 line_len;
    int                 endian;
    t_camera            camera;
    t_ray               shadow_ray;
    t_window            mlx_window;
}   t_data;

/* ft_atod */
int         handle_sign(const char *str, int *sign);
int         handle_digits(const char *str, double *value, int *count);
int         handle_fraction(const char *str, double *value, int *count);
int         ft_atod(const char *str, double *output);

/* utils */
t_object    *object_new(t_type type);
void        object_add(t_data *data, t_object *object);
int         object_error(t_data *data, t_object *object, char *message);
void        free_objects(t_object *object);
int         ft_atou(const char *str, double *output);
void        free_data(t_data *data);
int         set_error(t_data *data, char *message);
int         report_error(t_data *data);
int         validate_scene(t_data *data);

/* split advanced */
int         char_count(const char *str, char c);
void        free_fields(char **field);
int         fill_fields(const char *str, char del, char **output);
int         split_advanced(const char *str, char del, char **output);

/* tokenizer */
void        normalise_spaces(char *line);
char        **tokenizer(char *line);
int         count_tokens(char **token);
void        free_split(char **token);

/* dispatch */
int         id_token_match(const char *token, const char *id);
int         input_argc(const char *id);
int         dispatch(t_data *data, char **token);

/* file reader */
char        *append_and_free(char *dest, char *buffer, ssize_t n);
char        *file_reader(int fd);

/* parsing */
int         parsing_vector(const char *str, t_vec *vec);
int         parsing_direction(const char *str, t_vec *vec);
int         parsing_color(char const *str, t_color *color);
int         parsing_ambient(t_data *data, char **token);
int         parsing_light(t_data *d, char **token);
int         parsing_camera(t_data *d, char **token);
int         parsing_plane(t_data *data, char **token);
int         parsing_sphere(t_data *data, char **token);
int         parsing_cylinder(t_data *data, char **token);
int         extention_check(char *file);
int         processing_line(t_data *data, char *content, int start, int length);
int         parsing_lines(t_data *data, char *content);
int         exit_with_error(t_data *data, char *message);
int         parsing_scene(char *file, t_data *data);

/* window */
int         init_window(t_data *data);
int         close_window(t_data *data);

/* hooks */
int         key_hook(int keycode, t_data *data);
int         expose_hook(t_data *data);
void        setup_hooks(t_data *data);

#endif