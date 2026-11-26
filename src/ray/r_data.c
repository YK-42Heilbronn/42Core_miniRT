/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   r_data.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 14:09:41 by ykonka            #+#    #+#             */
/*   Updated: 2026/11/26 14:04:30 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double degrees_to_radians(double degrees)
{
	return ((degrees*M_PI) / 180.0);
}
void set_window_params(t_data *data, double w, double h)
{
	data->mlx_window.width = w;
	data->mlx_window.heigth = h;
}
void set_aspect_ratio(t_data *data)
{
	data->camera.view.a = data->mlx_window.width / data->mlx_window.heigth;
}
