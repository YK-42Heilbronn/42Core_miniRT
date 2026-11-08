/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unit.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlogin <mlogin@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 10:00:00 by mlogin            #+#    #+#             */
/*   Updated: 2026/09/10 10:00:00 by mlogin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* TEST PROGRAM - not part of the submission. */

#ifndef UNIT_H
# define UNIT_H

# include <stdio.h>
# include "../include/minirt.h"

/*
** ok   1 = the function under test must succeed, 0 = it must fail
** val  expected value when ok is 1 (unused otherwise)
** xfail  1 = this case is a KNOWN failure, reported but not counted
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
void	test_split3(int *fails);
void	test_atou8(int *fails);
void	test_dir(int *fails);
void	test_color(int *fails);

#endif
