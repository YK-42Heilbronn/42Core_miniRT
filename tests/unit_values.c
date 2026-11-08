/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unit_values.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlogin <mlogin@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 10:00:00 by mlogin            #+#    #+#             */
/*   Updated: 2026/09/10 10:00:00 by mlogin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* TEST PROGRAM - not part of the submission. */

#include "unit.h"

static const t_dcase	g_atou8[] = {
{"0", 1, 0.0, 0}, {"255", 1, 1.0, 0}, {"128", 1, 128.0 / 255.0, 0},
{"1", 1, 1.0 / 255.0, 0},
{"256", 0, 0, 0}, {"-1", 0, 0, 0}, {"", 0, 0, 0}, {"1a", 0, 0, 0},
{"25.5", 0, 0, 0}, {"999", 0, 0, 0}, {"+5", 0, 0, 0}, {" 5", 0, 0, 0},
{NULL, 0, 0, 0}
};

/*
** parse_dir accepts an in-range vector that is not unit length (0,1,1):
** finalize_scene normalizes it afterwards. It rejects the null vector and
** any component outside [-1,1].
*/
static const t_vcase	g_dir[] = {
{"0,0,1", 1, 0, 0, 1}, {"0,1,1", 1, 0, 1, 1}, {"-1,0,0", 1, -1, 0, 0},
{"0.5,0.5,0.5", 1, 0.5, 0.5, 0.5}, {"1,-1,1", 1, 1, -1, 1},
{"0,0,0", 0, 0, 0, 0}, {"2,0,0", 0, 0, 0, 0}, {"0,0,-1.5", 0, 0, 0, 0},
{"1,2", 0, 0, 0, 0}, {"1,1,1,1", 0, 0, 0, 0}, {"a,b,c", 0, 0, 0, 0},
{"", 0, 0, 0, 0},
{NULL, 0, 0, 0, 0}
};

static const t_scase	g_color[] = {
{"0,0,0", 1}, {"255,255,255", 1}, {"10,0,255", 1}, {"1,2,3", 1},
{"256,0,0", 0}, {"-1,0,0", 0}, {"25.5,0,0", 0}, {"255,0", 0},
{"255,0,255,", 0}, {"a,b,c", 0}, {"", 0}, {"255, 0, 255", 0},
{NULL, 0}
};

void	test_atou8(int *fails)
{
	double	out;
	int		i;
	int		rc;

	i = 0;
	while (g_atou8[i].in)
	{
		out = -1.0;
		rc = ft_atou8(g_atou8[i].in, &out);
		if (rc == 0 && g_atou8[i].ok && same(out, g_atou8[i].val))
			;
		else if (rc != 0 && !g_atou8[i].ok)
			;
		else
			fail_msg("ft_atou8", g_atou8[i].in, fails);
		i++;
	}
	printf("ft_atou8   %2d cases\n", i);
}

static int	dir_ok(const t_vcase *c, t_vec3 v, int rc)
{
	if (rc != 0)
		return (!c->ok);
	if (!c->ok)
		return (0);
	return (same(v.x, c->x) && same(v.y, c->y) && same(v.z, c->z));
}

void	test_dir(int *fails)
{
	t_vec3	v;
	int		i;
	int		rc;

	i = 0;
	while (g_dir[i].in)
	{
		v.x = 0;
		v.y = 0;
		v.z = 0;
		rc = parse_dir(g_dir[i].in, &v);
		if (!dir_ok(&g_dir[i], v, rc))
			fail_msg("parse_dir", g_dir[i].in, fails);
		i++;
	}
	printf("parse_dir  %2d cases\n", i);
}

void	test_color(int *fails)
{
	t_color	c;
	int		i;
	int		rc;

	i = 0;
	while (g_color[i].in)
	{
		rc = parse_color(g_color[i].in, &c);
		if ((rc == 0) != (g_color[i].ok != 0))
			fail_msg("parse_color", g_color[i].in, fails);
		i++;
	}
	printf("parse_col  %2d cases\n", i);
}
