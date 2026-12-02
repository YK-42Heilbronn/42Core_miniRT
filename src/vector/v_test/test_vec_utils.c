/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_vec_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:37:52 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/01 17:23:07 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <math.h>
#include "minirt.h"
#include "test.h"

t_vec make_vec(double x, double y, double z)
{
    t_vec v;

    v.x = x;
    v.y = y;
    v.z = z;
    v.type = 1;
    return (v);
}

int vec_equal(t_vec actual, t_vec expected, double epsilon)
{
    return (fabs(actual.x - expected.x) <= epsilon &&
            fabs(actual.y - expected.y) <= epsilon &&
            fabs(actual.z - expected.z) <= epsilon &&
            actual.type == expected.type);
}

int test_vec(const char *name, t_vec actual, t_vec expected, double epsilon)
{
    if (is_v_nan(&actual) == VEC_NAN)
    {
        printf(GREEN "PASS: %s\n" RESET, name);
        return (1);
    }
    if (vec_equal(actual, expected, epsilon))
    {
        printf(GREEN "PASS: %s\n" RESET, name);
        return (1);
    }
    printf(RED "FAIL: %s\n" RESET, name);
    printf("  expected: (%f, %f, %f), type=%d\n",
        expected.x, expected.y, expected.z, expected.type);
    printf("  actual:   (%f, %f, %f), type=%d\n",
        actual.x, actual.y, actual.z, actual.type);
    return (0);
}

int test_double(const char *name, double actual, double expected, double epsilon)
{
    if (isnan(actual) == isnan(expected))
    {
        printf(GREEN "PASS: %s\n" RESET, name);
        return (1);
    }
    if (fabs(actual - expected) <= epsilon)
    {
        printf(GREEN "PASS: %s\n" RESET, name);
        return (1);
    }
    printf(RED "FAIL: %s\n" RESET, name);
    printf("  expected: %f\n", expected);
    printf("  actual:   %f\n", actual);
    return (0);
}

int test_is_nan(const char *name, t_error actual, t_error expected)
{
    if (actual == expected)
    {
        printf(GREEN "PASS: %s\n" RESET, name);
        return (1);
    }
    printf(RED "FAIL: %s\n" RESET, name);
    printf("  expected: %d\n", expected);
    printf("  actual:   %d\n", actual);
    return (0);
}

int main(void)
{
    int passed;
    int total;
    t_vec vec;
    t_vec result;

    passed = 0;
    total = 0;

    /* get_world_basis_vector */
    result = get_world_basis_vector(1);
    total++;
    passed += test_vec("get_world_basis_vector: x axis",
        result, make_vec(1.0, 0.0, 0.0), 1e-9);

    result = get_world_basis_vector(2);
    total++;
    passed += test_vec("get_world_basis_vector: y axis",
        result, make_vec(0.0, 1.0, 0.0), 1e-9);

    result = get_world_basis_vector(3);
    total++;
    passed += test_vec("get_world_basis_vector: z axis",
        result, make_vec(0.0, 0.0, 1.0), 1e-9);

    result = get_world_basis_vector(0);
    total++;
    passed += test_vec("get_world_basis_vector: invalid axis 0",
        result, init_vec(), NAN);

    result = get_world_basis_vector(4);
    total++;
    passed += test_vec("get_world_basis_vector: invalid axis 4",
        result, init_vec(), NAN);

    /* get_vec_len */
    vec = make_vec(3.0, 4.0, 0.0);
    total++;
    passed += test_double("get_vec_len: 3-4-5 vector",
        get_vec_len(&vec), 5.0, 1e-9);

    vec = make_vec(1.0, 2.0, 2.0);
    total++;
    passed += test_double("get_vec_len: 1-2-2 vector",
        get_vec_len(&vec), 3.0, 1e-9);

    vec = make_vec(0.0, 0.0, 0.0);
    total++;
    passed += test_double("get_vec_len: zero vector",
        get_vec_len(&vec), 0.0, 1e-9);

    vec = make_vec(-3.0, 0.0, 4.0);
    total++;
    passed += test_double("get_vec_len: negative components",
        get_vec_len(&vec), 5.0, 1e-9);

    vec = make_vec(1.0, 2.0, 3.0);
    vec.y = NAN;
    total++;
    passed += test_double("get_vec_len: NaN input",
        get_vec_len(&vec), NAN, 0.0);

    /* normalize_vec */
    vec = make_vec(3.0, 4.0, 0.0);
    if (normalize_vec(&vec) == VEC_VALID)
	{
		total++;
		passed += test_vec("normalize_vec: 3-4-5 vector",
			vec, make_vec(0.6, 0.8, 0.0), 1e-9);
	}

    vec = make_vec(0.0, 0.0, 5.0);
    if (normalize_vec(&vec) == VEC_VALID)
	{
		total++;
		passed += test_vec("normalize_vec: z-axis vector",
			vec, make_vec(0.0, 0.0, 1.0), 1e-9);
	}
    vec = make_vec(-1.0, -1.0, -1.0);
    if (normalize_vec(&vec) == VEC_VALID)
	{
		total++;
		passed += test_vec("normalize_vec: negative vector",
			vec, make_vec(-1.0 / sqrt(3.0), -1.0 / sqrt(3.0), -1.0 / sqrt(3.0)), 1e-9);
	}
    vec = make_vec(0.0, 0.0, 0.0);
    if (normalize_vec(&vec) == VEC_VALID)
	{
		total++;
		passed += test_vec("normalize_vec: zero vector",
			vec, init_vec(), NAN);
	}
    vec = make_vec(1.0, 2.0, 3.0);
    vec.x = NAN;
    if (normalize_vec(&vec) == VEC_VALID)
	{
		total++;
		passed += test_vec("normalize_vec: NaN input",
			vec, init_vec(), NAN);
	}
    /* is_v_nan */
    vec = make_vec(1.0, 2.0, 3.0);
    total++;
    passed += test_is_nan("is_v_nan: valid vector",
        is_v_nan(&vec), VEC_VALID);

    vec = make_vec(1.0, 2.0, 3.0);
    vec.z = NAN;
    total++;
    passed += test_is_nan("is_v_nan: NaN component",
        is_v_nan(&vec), VEC_NAN);

    printf("\n%d/%d tests passed\n", passed, total);
    return (passed == total ? 0 : 1);
}
