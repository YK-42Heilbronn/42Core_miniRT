/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unit_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlogin <mlogin@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 10:00:00 by mlogin            #+#    #+#             */
/*   Updated: 2026/09/10 10:00:00 by mlogin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* TEST PROGRAM - not part of the submission. */

#include "unit.h"

int	same(double a, double b)
{
	return (fabs(a - b) < 1e-9);
}

void	fail_msg(const char *group, const char *in, int *fails)
{
	printf("  FAIL  %s(\"%.40s\")\n", group, in);
	(*fails)++;
}

void	xfail_msg(const char *group, const char *in)
{
	printf("  XFAIL %s(\"%.20s...\") known gap, not counted\n", group, in);
}

int	main(void)
{
	int	fails;

	fails = 0;
	printf("--- unit tests ---\n");
	test_atod(&fails);
	test_split3(&fails);
	test_atou8(&fails);
	test_dir(&fails);
	test_color(&fails);
	if (fails == 0)
		printf("all unit tests passed\n");
	else
		printf("%d unit test(s) FAILED\n", fails);
	return (fails != 0);
}
