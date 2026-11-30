/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_and_close.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 12:50:46 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/30 22:07:21 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int init_window(t_data *data)
{
    data->mlx = mlx_init(WIN_W, WIN_H, "miniRT", true);
    if (!data->mlx)
        return (1);
    data->image = mlx_new_image(data->mlx, (uint32_t)WIN_W, (uint32_t)WIN_W);
    if (!data->image)
        return (1);
    if (mlx_image_to_window(data->mlx, data->image, 0, 0) < 0)
        return (1);
    return (0);
}

void close_window(void *param)
{
    t_data *data;
    
    data = (t_data *)param;
    mlx_close_window(data->mlx);
}
