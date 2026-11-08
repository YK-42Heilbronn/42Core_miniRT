/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unit.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ileongar <ileongar@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 18:00:00 by ileongar          #+#    #+#             */
/*   Updated: 2026/11/08 18:00:00 by ileongar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* TEST PROGRAM - not part of the submission. */

#ifndef UNIT_H
# define UNIT_H

# include <stdio.h>
# include "minirt.h"

/*
** ok     1 = the function under test must succeed, 0 = it must fail
** val    expected value when ok is 1
** xfail  1 = known gap: reported but not counted as a failure
*/
typedef struct s_dcase
{
	char	*in;
	int		ok;
	double	val;
	int		xfail;
}	t_dcase;

typedef struct s_scase
{
	char	*in;
	int		ok;
}	t_scase;

typedef struct s_vcase
{
	char	*in;
	int		ok;
	double	x;
	double	y;
	double	z;
}	t_vcase;

int		same(double a, double b);
void	fail_msg(const char *group, const char *in, int *fails);
void	xfail_msg(const char *group, const char *in);
void	test_atod(int *fails);
void	test_split(int *fails);
void	test_atou(int *fails);
void	test_direction(int *fails);
void	test_colour(int *fails);

#endif
