/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_advanced.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 16:45:29 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 19:36:50 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int char_count(const char *str, char c)
{
    int i;
    int n;

    i = 0;
    n = 0;
    while (str[i])
    {
        if (str[i] == c)
            n++;
        i++;
    }
    return (n);
}

void    free_fields(char **field)
{
    int i;
    
    i = 0;
    while (i < 3)
    {
        free(field[i]);
        field[i] = NULL;
        i++;
    }
}

int fill_fields(const char *str, char del, char **output)
{
    int i;
    int start;
    int field;

    i = 0;
    start = 0;
    field = 0;
    while (field < 3)
    {
        while (str[i] && str[i] != del)
            i++;
        if (i == start)
            return (1);
        output[field] = ft_substr(str, (unsigned int)start, (size_t)(i - start));
        if (!output[field])
            return (1);
        field++;
        if (str[i])
            i++;
        start = i;
    }
    return (0);
}

int split_advanced(const char *str, char del, char **output)
{
    output[0] = NULL;
    output[1] = NULL;
    output[2] = NULL;
    if (char_count(str, del) != 2)
        return (1);
    if (fill_fields(str, del, output))
    {
        free_fields(output);
        return (1);
    }
    return (0);
}
