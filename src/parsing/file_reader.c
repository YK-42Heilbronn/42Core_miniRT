/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_reader.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 21:24:36 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 18:10:44 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

char *append_and_free(char *dest, char *buffer, ssize_t n)
{
    char    *output;
    size_t  length;

    length = ft_strlen(dest);
    output = malloc(length + (size_t)n + 1);
    if (!output)
    {
        free(dest);
        return (NULL);
    }
    ft_memcpy(output, dest, length);
    ft_memcpy(output + length, buffer, (size_t)n);
    output[length + (size_t)n] = '\0';
    free(dest);
    return (output);
}

/* file reader puts the file into one string */

char    *file_reader(int fd)
{
    char    buffer[BUFFER_SIZE];
    char    *content;
    ssize_t n;

    content = ft_calloc(1,1);
    if (!content)
        return (NULL);
    n = read(fd, buffer, BUFFER_SIZE);
    while (n > 0)
    {
        content = append_and_free(content, buffer, n);
        if (!content)
            return (NULL);
        n = read(fd, buffer, BUFFER_SIZE);
    }
    if (n < 0)
    {
        free(content);
        return (NULL);
    }
    return (content);
}
