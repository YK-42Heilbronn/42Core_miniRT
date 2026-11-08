/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unit_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 18:00:00 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 18:00:00 by ileongar         ###   ########.fr       */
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
	test_split(&fails);
	test_atou(&fails);
	test_direction(&fails);
	test_colour(&fails);
	if (fails == 0)
		printf("all unit tests passed\n");
	else
		printf("%d unit test(s) FAILED\n", fails);
	return (fails != 0);
}
