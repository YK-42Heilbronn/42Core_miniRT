/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_t_objects.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 02:19:30 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/03 02:27:30 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"
#include "test.h"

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
        return (1);

    set_window_params(&data, 800, 400);
	t_object* next = data.objects;
	printf("len: %d\n========\n", get_objects_len(&(data.objects)));
	while (next)
	{
		printf("index: %d\ntype: %d\n------\n", next->index, next->type);
		next = next->next;
	}

    return (0);
}
