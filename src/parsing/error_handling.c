/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 14:30:11 by ileongar          #+#    #+#             */
/*   Updated: 2026/10/27 20:39:39 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*
** Function stores the message instead of printing it, so prase_lines can prefix
** the line number once, tz the point where it knows it 
*/

int set_error(t_data *data, char *message)
{
    data->error_message = message;
    return (1);
}

int report_error(t_data *data)
{
    write(2, "Error\n", 6);
    if (data->error_line > 0)
    {
        write(2, "line ", 5);
        ft_putnbr_fd(data->error_line, 2);
        write(2, ": ", 2);
    }
    if (data->error_message)
        write(2, data->error_message, ft_strlen(data->error_message));
    write(2, "\n", 1);
    return (1);
}
