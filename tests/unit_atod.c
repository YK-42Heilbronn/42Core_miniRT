/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unit_atod.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 18:00:00 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 18:00:00 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* TEST PROGRAM - not part of the submission. Tests ft_atod and split_advanced. */

#include "unit.h"

/*
** The last entry is 1 followed by 400 zeros. ft_atod has no overflow guard,
** so it parses to infinity instead of being rejected - an infinite diameter
** would reach the renderer and NaN every ray. Marked xfail until a bound is
** added inside handle_digits / handle_fraction.
*/
static const t_dcase	g_atod[] = {
{"42", 1, 42.0, 0}, {"-1.5", 1, -1.5, 0}, {"+0.3", 1, 0.3, 0},
{".5", 1, 0.5, 0}, {"3.", 1, 3.0, 0}, {"0", 1, 0.0, 0},
{"-0.0", 1, 0.0, 0}, {"000.5", 1, 0.5, 0}, {"1.25", 1, 1.25, 0},
{"-0.000001", 1, -0.000001, 0}, {"180", 1, 180.0, 0},
{"20.6", 1, 20.6, 0}, {"-50.0", 1, -50.0, 0}, {"21.42", 1, 21.42, 0},
{"", 0, 0, 0}, {".", 0, 0, 0}, {"1.2.3", 0, 0, 0}, {"12ab", 0, 0, 0},
{"--4", 0, 0, 0}, {"abc", 0, 0, 0}, {"+", 0, 0, 0}, {"-", 0, 0, 0},
{" 1", 0, 0, 0}, {"1 ", 0, 0, 0}, {"1e5", 0, 0, 0}, {"+-1", 0, 0, 0},
{"0x10", 0, 0, 0}, {",", 0, 0, 0}, {"1,2", 0, 0, 0},
{"1000000000000000000000000000000000000000000000000000000000000000000000"
	"0000000000000000000000000000000000000000000000000000000000000000000000"
	"0000000000000000000000000000000000000000000000000000000000000000000000"
	"0000000000000000000000000000000000000000000000000000000000000000000000"
	"00000000000000000000000000000000000000000000000000000000000000000000",
	0, 0, 1},
{NULL, 0, 0, 0}
};

static const t_scase	g_split[] = {
{"1,2,3", 1}, {"0,0,0", 1}, {"-1,-2,-3", 1}, {"1.5,2.5,3.5", 1},
{"a,b,c", 1}, {"255,255,255", 1},
{"1,2", 0}, {"1,2,3,4", 0}, {"1,,2", 0}, {",1,2", 0}, {"1,2,", 0},
{"", 0}, {",,", 0}, {"1,2,3,", 0}, {"123", 0}, {",", 0},
{NULL, 0}
};

static void	run_atod_case(const t_dcase *c, int *fails)
{
	double	out;
	int		rc;

	out = 0.0;
	rc = ft_atod(c->in, &out);
	if (rc == 0 && c->ok && same(out, c->val))
		return ;
	if (rc != 0 && !c->ok)
		return ;
	if (c->xfail)
		return (xfail_msg("ft_atod", c->in));
	fail_msg("ft_atod", c->in, fails);
}

void	test_atod(int *fails)
{
	int	i;

	i = 0;
	while (g_atod[i].in)
	{
		run_atod_case(&g_atod[i], fails);
		i++;
	}
	printf("ft_atod         %2d cases\n", i);
}

void	test_split(int *fails)
{
	char	*f[3];
	int		i;
	int		rc;

	i = 0;
	while (g_split[i].in)
	{
		rc = split_advanced(g_split[i].in, ',', f);
		if (rc == 0)
			free_fields(f);
		if ((rc == 0) != (g_split[i].ok != 0))
			fail_msg("split_advanced", g_split[i].in, fails);
		i++;
	}
	printf("split_advanced  %2d cases\n", i);
}
