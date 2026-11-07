/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parcing_scene.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 17:33:43 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/07 17:41:41 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int extention_check(char *file)
{
    size_t length;
    
    length = ft_strlen(file);
    if (length < 4)
        return (1);
    return(ft_strncmp(file + length - 3, ".rt", 4) != 0);
}

