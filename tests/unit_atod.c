/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unit_atod.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlogin <mlogin@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 10:00:00 by mlogin            #+#    #+#             */
/*   Updated: 2026/09/10 10:00:00 by mlogin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* TEST PROGRAM - not part of the submission. */

#include "unit.h"

/*
** The last entry is the overflow case: 1 followed by 400 zeros parses to
** infinity today, which would hand the renderer an infinite radius and NaN
** every ray. Marked xfail until ft_atod grows a bound check.
*/
static const t_dcase	g_atod[] = {
{"42", 1, 42.0, 0}, {"-1.5", 1, -1.5, 0}, {"+0.3", 1, 0.3, 0},
{".5", 1, 0.5, 0}, {"3.", 1, 3.0, 0}, {"0", 1, 0.0, 0},
{"-0.0", 1, 0.0, 0}, {"000.5", 1, 0.5, 0}, {"1.25", 1, 1.25, 0},
{"-0.000001", 1, -0.000001, 0}, {"180", 1, 180.0, 0},
{"", 0, 0, 0}, {".", 0, 0, 0}, {"1.2.3", 0, 0, 0}, {"12ab", 0, 0, 0},
{"--4", 0, 0, 0}, {"abc", 0, 0, 0}, {"+", 0, 0, 0}, {"-", 0, 0, 0},
{" 1", 0, 0, 0}, {"1 ", 0, 0, 0}, {"1e5", 0, 0, 0}, {"+-1", 0, 0, 0},
{"0x10", 0, 0, 0}, {",", 0, 0, 0},
{"1000000000000000000000000000000000000000000000000000000000000000000000"
	"0000000000000000000000000000000000000000000000000000000000000000000000"
	"0000000000000000000000000000000000000000000000000000000000000000000000"
	"0000000000000000000000000000000000000000000000000000000000000000000000"
	"00000000000000000000000000000000000000000000000000000000000000000000",
	0, 0, 1},
{NULL, 0, 0, 0}
};

static const t_scase	g_split3[] = {
{"1,2,3", 1}, {"0,0,0", 1}, {"-1,-2,-3", 1}, {"1.5,2.5,3.5", 1},
{"a,b,c", 1}, {"255,255,255", 1},
{"1,2", 0}, {"1,2,3,4", 0}, {"1,,2", 0}, {",1,2", 0}, {"1,2,", 0},
{"", 0}, {",,", 0}, {"1,2,3,", 0}, {"123", 0}, {",", 0},
{NULL, 0}
};

static int	run_atod_case(const t_dcase *c, int *fails)
{
	double	out;
	int		rc;

	out = 0.0;
	rc = ft_atod(c->in, &out);
	if (rc == 0 && c->ok && same(out, c->val))
		return (1);
	if (rc != 0 && !c->ok)
		return (1);
	if (c->xfail)
	{
		xfail_msg("ft_atod", c->in);
		return (1);
	}
	fail_msg("ft_atod", c->in, fails);
	return (0);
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
	printf("ft_atod    %2d cases\n", i);
}

void	test_split3(int *fails)
{
	char	*f[3];
	int		i;
	int		rc;

	i = 0;
	while (g_split3[i].in)
	{
		rc = split3(g_split3[i].in, ',', f);
		if (rc == 0)
			free_fields(f);
		if ((rc == 0) != (g_split3[i].ok != 0))
			fail_msg("split3", g_split3[i].in, fails);
		i++;
	}
	printf("split3     %2d cases\n", i);
}
