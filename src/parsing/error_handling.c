/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 14:30:11 by ileongar          #+#    #+#             */
/*   Updated: 2026/09/12 14:42:22 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mitirt.h"

int error_message(char *message)
{
    write(2, "Error\n", 6);
    write(2, message, ft_strlen(message));
    write(2, "\n", 1);
    return (1);
}

