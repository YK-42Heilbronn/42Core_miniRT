/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/27 20:00:25 by ileongar          #+#    #+#             */
/*   Updated: 2026/10/27 21:23:37 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/* every whitespace character becomes a plain space so that a singe ft_split on ' ' handles one or more spaces and arrays */

void normalise_spaces(char *line)
{
    int i;
    
    i = 0;
    while (line[i])
    {
        if (line[i] == '\t' || line[i] == '\v' || line[i] == '\f' || line[i] == '\r')
            line[i] == ' ';
        i++;
    }
}

char **tokenizer(char *line)
{
	normalise_spaces(line);
	return(ft_split(line, ' '));
}

int count_tokens(char **token)
{
	int n;

	n = 0;
	while (token[n])
		n++;
	return (n);
}

void free_split(chat **token)
{
    int i;

    if (!array)
        return ;
    i = 0;
    while (array[i])
    {
        free(array[i]);
        i++;
    }
    free(array);
}
