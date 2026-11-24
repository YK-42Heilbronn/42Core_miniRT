/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersection.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:31:56 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/24 18:34:13 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INTERSECTION_H
# define INTERSECTION_H

#include "minirt.h"
#include "ray.h"

typedef struct s_sphere
{
	double a;
	double b;
	double c;
	int intersected;
	t_vec dis_vec;
} t_sphere;




#endif