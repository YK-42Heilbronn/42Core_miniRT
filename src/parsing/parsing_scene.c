/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_scene.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 17:33:43 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 19:55:09 by ileongar         ###   ########.fr       */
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

int processing_line(t_data *data, char *content, int start, int length)
{
    char    *line;
    char    **token;
    int     result;

    if (length == 0)
        return (0);
    line = ft_substr(content, (unsigned int)start, (size_t)length);
    if (!line)
        return(set_error(data, "ft_substr / memory allocation failed"));
    token = tokenizer(line);
    free(line);
    if (!token)
        return(set_error(data, "token / memory allocation failed"));
    result = 0;
    if (token[0])
        result = dispatch(data, token);
    free_split(token);
    return(result);
}

/* walks the buffer by hand rather than using ft_split on \n sign,
** as ft_split collapses blank lines and the reported line numbers would drift */

int parsing_lines(t_data *data, char *content)
{
    int i;
    int start;

    i = 0;
    start = 0;
    data->error_line = 1;
    while (1)
    {
        if (content[i] == '\n' || content[i] == '\0')
        {
            if (processing_line(data, content, start, i - start))
                return (1);
            if (content[i] == '\0')
                return (0);
            data->error_line++;
            start = i + 1;
        }
        i++;
    }
}

int exit_with_error(t_data *data, char *message)
{
    if (message)
        set_error(data, message);
    report_error(data);
    free_data(data);
    return (1);
}

int parsing_scene(char *file, t_data *data)
{
    int fd;
    char *content;

    data->error_line = 0;
    if (extention_check(file))
        return (exit_with_error(data, "scene file must have the .rt extension"));
    fd = open(file, O_RDONLY);
    if (fd < 0)
        return(exit_with_error(data, strerror(errno)));
    content = file_reader(fd);
    close (fd);
    if (!content)
        return (exit_with_error(data, "could not read the scene file"));
    if (parsing_lines(data, content))
    {
        free(content);
        return(exit_with_error(data, NULL));
    }
    free(content);
    if (validate_scene(data))
        return (exit_with_error(data, NULL));
    return (0);
}
