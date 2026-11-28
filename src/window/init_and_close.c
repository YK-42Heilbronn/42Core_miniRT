/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_and_close.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 12:50:46 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/28 17:47:36 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int init_window(t_data *data)
{
    char    title[] = "miniRT";
    
    data->mlx = mlx_init();
    if (!data->mlx)
        return (1);
    data->window = mlx_new_window(data->mlx, WIN_W, WIN_H, title);
    if (!data->window)
        return (1);
    data->image = mlx_new_image(data->mlx, WIN_W, WIN_H);
    if (!data->image)
        return (1);
    data->addr = mlx_get_data_addr(data->image, &data->bpp, &data->line_len, &data->endian);
    if (!data->addr)
        return (1);
    return (0);
}

int close_window(t_data *data)
{
    if (data->image)
        mlx_destroy_image(data->mlx, data->image);
    if (data->window)
        mlx_destroy_window(data->mlx, data->window);
    free_data(data);
    exit (0);
    return (0);
}
