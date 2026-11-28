/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 17:42:47 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/28 17:56:04 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int key_hook(int keycode, t_data *data)
{
    if (keycode == KEY_ESC)
        close_window(data);
    return (0);
}

int expose_hook(t_data *data)
{
    mlx_put_image_to_window(data->mlx, data->window, data->image, 0, 0);
    return (0);
}

void setup_hooks(t_data *data)
{
    mlx_hook(data->window, 2, 1L << 0, key_hook, data);
    mlx_hook(data->window, 17, 0L, close_window, data);
    mlx_hook(data->window, 12, 1L << 15, expose_hook, data);
}