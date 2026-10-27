/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 14:30:11 by ileongar          #+#    #+#             */
/*   Updated: 2026/10/27 19:45:59 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

// int error_message(char *message)
// {
//     write(2, "Error\n", 6);
//     write(2, message, ft_strlen(message));
//     write(2, "\n", 1);
//     return (1);
// }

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

/* frees half-built object first, so the error path cannot leak */

int object_error(t_data *data, t_object *object, char *message)
{
    free(object);
    return (set_error(data, message));
}
