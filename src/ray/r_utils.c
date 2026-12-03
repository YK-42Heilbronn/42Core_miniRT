/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   r_data.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 14:09:41 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/02 23:36:34 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double degrees_to_radians(double degrees)
{
	return ((degrees*M_PI) / 180.0);
}

t_error set_window_params(t_data *data, double w, double h)
{
	if (isnan(w) && isnan(h))
	{
		data->mlx_window.width = 0.0;
		data->mlx_window.heigth = 0.0;
		return (WINDOW_CONFIG_FAIL);
	}
	data->mlx_window.width = w;
	data->mlx_window.heigth = h;
	return (WINDOW_CONFIG_SUCCESS);
}

void set_aspect_ratio(t_data *data)
{
	data->camera.view.a = data->mlx_window.width / data->mlx_window.heigth;
}
