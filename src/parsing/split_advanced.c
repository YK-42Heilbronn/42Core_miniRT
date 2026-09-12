/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_advanced.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 16:45:29 by ileongar          #+#    #+#             */
/*   Updated: 2026/09/12 17:18:20 by ileongar         ###   ########.fr       */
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

void    free_fields(char **f)
{
    int i;
    
    i = 0;
    while (i < 3)
    {
        free(f[i]);
        f[i] = NULL;
        i++;
    }
}

int fill_fields(const char *str, char del, char **output)
{
    int i;
    int start;
    int f;

    i = 0;
    start = 0;
    f = 0;
    while (f < 3)
    {
        while (str[i] && str[i] != del)
            i++;
        if (i == start)
            return (1);
        output[f] = ft_substr(str, (unsigned int)start, (size_t)(i - start));
        if (!output[f])
            return (1);
        f++;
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
