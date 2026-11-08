/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unit_values.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 18:00:00 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 18:00:00 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* TEST PROGRAM - tests ft_atou, parsing_direction, parsing_color. */

#include "unit.h"

static const t_dcase	g_atou[] = {
{"0", 1, 0.0, 0}, {"255", 1, 1.0, 0}, {"128", 1, 128.0 / 255.0, 0},
{"1", 1, 1.0 / 255.0, 0}, {"10", 1, 10.0 / 255.0, 0},
{"256", 0, 0, 0}, {"-1", 0, 0, 0}, {"", 0, 0, 0}, {"1a", 0, 0, 0},
{"25.5", 0, 0, 0}, {"999", 0, 0, 0}, {"+5", 0, 0, 0}, {" 5", 0, 0, 0},
{NULL, 0, 0, 0}
};

/*
** parsing_direction accepts an in-range vector that is not unit length
** (0,1,1): validate_scene normalises it afterwards. It rejects the null
** vector and any component outside [-1,1].
*/
static const t_vcase	g_dir[] = {
{"0,0,1", 1, 0, 0, 1}, {"0,1,1", 1, 0, 1, 1}, {"-1,0,0", 1, -1, 0, 0},
{"0.5,0.5,0.5", 1, 0.5, 0.5, 0.5}, {"1,-1,1", 1, 1, -1, 1},
{"0.577,0.577,0.577", 1, 0.577, 0.577, 0.577},
{"0,0,0", 0, 0, 0, 0}, {"2,0,0", 0, 0, 0, 0}, {"0,0,-1.5", 0, 0, 0, 0},
{"1,2", 0, 0, 0, 0}, {"1,1,1,1", 0, 0, 0, 0}, {"a,b,c", 0, 0, 0, 0},
{"", 0, 0, 0, 0},
{NULL, 0, 0, 0, 0}
};

static const t_scase	g_colour[] = {
{"0,0,0", 1}, {"255,255,255", 1}, {"10,0,255", 1}, {"1,2,3", 1},
{"256,0,0", 0}, {"-1,0,0", 0}, {"25.5,0,0", 0}, {"255,0", 0},
{"255,0,255,", 0}, {"a,b,c", 0}, {"", 0}, {"255, 0, 255", 0},
{NULL, 0}
};

void	test_atou(int *fails)
{
	double	out;
	int		i;
	int		rc;

	i = 0;
	while (g_atou[i].in)
	{
		out = -1.0;
		rc = ft_atou(g_atou[i].in, &out);
		if (!((rc == 0 && g_atou[i].ok && same(out, g_atou[i].val))
				|| (rc != 0 && !g_atou[i].ok)))
			fail_msg("ft_atou", g_atou[i].in, fails);
		i++;
	}
	printf("ft_atou         %2d cases\n", i);
}

static int	dir_ok(const t_vcase *c, t_vec v, int rc)
{
	if (rc != 0)
		return (!c->ok);
	if (!c->ok)
		return (0);
	return (same(v.x, c->x) && same(v.y, c->y) && same(v.z, c->z));
}

void	test_direction(int *fails)
{
	t_vec	v;
	int		i;
	int		rc;

	i = 0;
	while (g_dir[i].in)
	{
		v.x = 0;
		v.y = 0;
		v.z = 0;
		rc = parsing_direction(g_dir[i].in, &v);
		if (!dir_ok(&g_dir[i], v, rc))
			fail_msg("parsing_direction", g_dir[i].in, fails);
		i++;
	}
	printf("parsing_dir     %2d cases\n", i);
}

void	test_colour(int *fails)
{
	t_color	c;
	int		i;
	int		rc;

	i = 0;
	while (g_colour[i].in)
	{
		rc = parsing_color(g_colour[i].in, &c);
		if ((rc == 0) != (g_colour[i].ok != 0))
			fail_msg("parsing_color", g_colour[i].in, fails);
		i++;
	}
	printf("parsing_color   %2d cases\n", i);
}
