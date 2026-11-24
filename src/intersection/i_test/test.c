/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 17:05:59 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/11/24 17:17:12 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test.h"

void get_object_type(t_data *data)
{
	t_object *next;
	next = data->objects;
	while (next)
	{
		switch(next->type)
		{
			case 1:
				printf("obj type: PLANE\n");
				break;
			case 2:
				printf("obj type: CYLINDER\n");
				break;
			default:
				printf("obj type: SPHERE\n");
				break;
		}
		next = next->next;
	}
}

int main(int argc, char* argv[])
{
    t_data  data;

    if (argc != 2)
    {
        write(2, "Error\nusage: ./miniRT <scene.rt>\n", 33);
        return (1);
    }
    ft_bzero(&data, sizeof(t_data));
    if (parsing_scene(argv[1], &data))
	{
		return (1);
	}

	get_object_type(&data);

}
