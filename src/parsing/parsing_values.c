/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_values.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 17:23:13 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/29 17:20:55 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int parsing_vector(const char *str, t_vec *vec)
{
    char    *field[3];
    double  comp_vec[3];
    int     i;
    
    if (split_advanced(str, ',', field))
        return (1);
    i = 0;
    while (i < 3)
    {
        if (ft_atod(field[i], &comp_vec[i]))
        {
            free_fields(field);
            return (1);
        }
        i++;
    }
    free_fields(field);
    vec->x = comp_vec[0];
    vec->y = comp_vec[1];
    vec->z = comp_vec[2];
    return (0);
}

/*
** Orientation vector: each component in [-1,1] and the vector not null.
** Subject calls them "normalised" but does not say what to do with an
** in-range vector that is not unit length (e.g. 0,1,1), so we accept it
** and noremalise it later in finalise_scene()
*/

/* fabs() means floating-point absolute value */

int parsing_direction(const char *str, t_vec *vec)
{
    if (parsing_vector(str, vec))
        return (1);
    if (vec->x < -1.0 || vec->x > 1.0)
        return (1);
    if (vec->y < -1.0 || vec->y > 1.0)
        return (1);
    if (vec->z < -1.0 || vec->z > 1.0)
        return (1);
    if (fabs(vec->x) < EPSILON && fabs(vec->y) < EPSILON && fabs(vec->z) < EPSILON)
        return (1);
    return (0);
}

// @COMMENT: why amb-color is set to all fields 1.0
int parsing_color(char const *str, t_color *color)
{
    char    *field[3];
    double  comp_color[3];
    int     i;

    if (split_advanced(str, ',', field))
        return (1);
    i = 0;
    while (i < 3)
    {
        if(ft_atou(field[i], &comp_color[i]))
        {
            free_fields(field);
            return (1);
        }
        i++;
    }
    free_fields(field);
    color->x = comp_color[0];
    color->y = comp_color[1];
    color->z = comp_color[2];
    return (0);
}
