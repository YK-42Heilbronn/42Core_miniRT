/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatch.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 20:38:04 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 18:56:38 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/* check for exact match: "SP" and "sphere" are errors, not aliaces for "sp" */

int id_token_match(const char *token, const char *id)
{
    return (ft_strncmp(token, id, ft_strlen(id) + 1) == 0);
}

/* total field count including the identifier itself, -1 is unknown */

int input_argc(const char *id)
{
    if (id_token_match(id, "A"))
        return (3);
    if (id_token_match(id, "C") || id_token_match(id, "L"))
        return (4);
    if (id_token_match(id, "sp") || id_token_match(id, "pl"))
        return (4);
    if (id_token_match(id, "cy"))
        return (6);
    return (-1);
}

int dispatch(t_data *data, char **token)
{
    int input;

    input = input_argc(token[0]);
    if (input < 0)
        return (set_error(data, "unknown element identifier"));
    if (count_tokens(token) != input)
        return (set_error(data, "wrong number of fields for this element"));
    if (id_token_match(token[0], "A"))
        return (parsing_ambient(data, token));
    if (id_token_match(token[0], "C"))
        return (parsing_camera(data, token));
    if (id_token_match(token[0], "L"))
        return (parsing_light(data, token));
    if (id_token_match(token[0], "sp"))
        return (parsing_sphere(data, token));    
    if (id_token_match(token[0], "pl"))
        return (parsing_plane(data, token));
    if (id_token_match(token[0], "cy"))
        return (parsing_cylinder(data, token));
    return (set_error(data, "unknown element identifier"));
}
