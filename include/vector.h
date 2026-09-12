/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 18:52:46 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/09/11 18:56:29 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VECTOR_H
# define VECTOR_H
# include "math.h"

typedef struct s_vector
{
    float	v_x;
    float	v_y;
    float	v_z;
}	t_vector;

typedef struct s_point
{
    float	p_x;
    float	p_y;
    float	p_z;
}	t_point;

#endif