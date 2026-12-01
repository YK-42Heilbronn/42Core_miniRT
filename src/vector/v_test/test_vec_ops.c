/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_vec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 09:58:53 by ykonka            #+#    #+#             */
/*   Updated: 2026/12/01 10:29:45 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "test.h"
#include "vector.h" /* change this include to match your project */

static int tests_run = 0;
static int tests_failed = 0;

static void check_double(const char *name, double actual, double expected)
{
    tests_run++;
    if (fabs(actual - expected) > 1e-9)
    {
        tests_failed++;
        printf(RED "FAIL %s: expected %.12f, got %.12f\n" RESET,
            name, expected, actual);
    }
    else
    {
        printf(GREEN "PASS %s\n" RESET, name);
    }
}

static void check_vec(const char *name, t_vec actual, t_vec expected)
{
    tests_run++;
    if (fabs(actual.x - expected.x) > 1e-9
        || fabs(actual.y - expected.y) > 1e-9
        || fabs(actual.z - expected.z) > 1e-9
        || actual.type != expected.type)
    {
        tests_failed++;
        printf(RED "FAIL %s: expected (%.12f, %.12f, %.12f, type=%d), "
            "got (%.12f, %.12f, %.12f, type=%d)\n" RESET,
            name,
            expected.x, expected.y, expected.z, expected.type,
            actual.x, actual.y, actual.z, actual.type);
    }
    else
    {
        printf(GREEN "PASS %s\n" RESET, name);
    }
}

static void test_scale_vec(void)
{
    t_vec v;
    t_vec result;

    printf("\n--- scale_vec ---\n");

    v = init_vec();
    v.x = 1.0;
    v.y = -2.0;
    v.z = 3.0;
    v.type = 1;

    result = scale_vec(v, 2.0);
    check_vec("scale by 2", result, (t_vec){2.0, -4.0, 6.0, 1});

    result = scale_vec(v, -1.0);
    check_vec("scale by -1", result, (t_vec){-1.0, 2.0, -3.0, 1});

    result = scale_vec(v, 0.0);
    check_vec("scale by 0", result, (t_vec){0.0, 0.0, 0.0, 1});

    result = scale_vec(v, 0.5);
    check_vec("scale by 0.5", result, (t_vec){0.5, -1.0, 1.5, 1});

    v.x = NAN;
    result = scale_vec(v, 2.0);
    check_vec("scale NaN vector", result, (t_vec){NAN, NAN, NAN, 1});
}

static void test_add_vecs(void)
{
    t_vec a;
    t_vec b;
    t_vec result;

    printf("\n--- add_vecs ---\n");

    a = init_vec();
    a.x = 1.0;
    a.y = 2.0;
    a.z = 3.0;
    a.type = 1;

    b = init_vec();
    b.x = 4.0;
    b.y = -5.0;
    b.z = 6.0;
    b.type = 1;

    result = add_vecs(&a, &b);
    check_vec("basic addition", result, (t_vec){5.0, -3.0, 9.0, 1});

    result = add_vecs(&a, &a);
    check_vec("add same vector", result, (t_vec){2.0, 4.0, 6.0, 1});

    b.x = -1.0;
    b.y = -2.0;
    b.z = -3.0;
    result = add_vecs(&a, &b);
    check_vec("add inverse vector", result, (t_vec){0.0, 0.0, 0.0, 1});

    b.x = NAN;
    result = add_vecs(&a, &b);
    check_vec("add NaN vector", result, (t_vec){NAN, NAN, NAN, 1});
}

static void test_sub_vecs(void)
{
    t_vec a;
    t_vec b;
    t_vec result;

    printf("\n--- sub_vecs ---\n");

    a = init_vec();
    a.x = 10.0;
    a.y = -4.0;
    a.z = 7.0;
    a.type = 1;

    b = init_vec();
    b.x = 3.0;
    b.y = 5.0;
    b.z = -2.0;
    b.type = 1;

    result = sub_vecs(&a, &b);
    check_vec("basic subtraction", result, (t_vec){7.0, -9.0, 9.0, 1});

    result = sub_vecs(&a, &a);
    check_vec("subtract same vector", result, (t_vec){0.0, 0.0, 0.0, 1});

    result = sub_vecs(&b, &a);
    check_vec("reverse subtraction", result, (t_vec){-7.0, 9.0, -9.0, 1});

    b.z = NAN;
    result = sub_vecs(&a, &b);
    check_vec("subtract NaN vector", result, (t_vec){NAN, NAN, NAN, 1});
}

static void test_dot_product(void)
{
    t_vec a;
    t_vec b;

    printf("\n--- dot_product ---\n");

    a = init_vec();
    a.x = 1.0;
    a.y = 2.0;
    a.z = 3.0;
    a.type = 1;

    b = init_vec();
    b.x = 4.0;
    b.y = -5.0;
    b.z = 6.0;
    b.type = 1;

    check_double("basic dot product", dot_product(&a, &b), 12.0);

    check_double("dot product same vector", dot_product(&a, &a), 14.0);

    b.x = 1.0;
    b.y = 0.0;
    b.z = 0.0;
    a.x = 0.0;
    a.y = 1.0;
    a.z = 0.0;
    check_double("perpendicular vectors", dot_product(&a, &b), 0.0);

    a.x = 2.0;
    a.y = 0.0;
    a.z = 0.0;
    check_double("parallel vectors", dot_product(&a, &b), 2.0);

    a.x = -2.0;
    check_double("opposite vectors", dot_product(&a, &b), -2.0);

    a.x = NAN;
    check_double("dot product NaN vector", dot_product(&a, &b), NAN);
}

static void test_cross_product(void)
{
    t_vec a;
    t_vec b;
    t_vec result;

    printf("\n--- cross_product ---\n");

    a = init_vec();
    a.x = 1.0;
    a.y = 0.0;
    a.z = 0.0;
    a.type = 1;

    b = init_vec();
    b.x = 0.0;
    b.y = 1.0;
    b.z = 0.0;
    b.type = 1;

    result = cross_product(&a, &b);
    check_vec("x cross y", result, (t_vec){0.0, 0.0, 1.0, 1});

    result = cross_product(&b, &a);
    check_vec("y cross x", result, (t_vec){0.0, 0.0, -1.0, 1});

    result = cross_product(&a, &a);
    check_vec("cross same vector", result, (t_vec){0.0, 0.0, 0.0, 1});

    b.x = 2.0;
    b.y = 0.0;
    b.z = 0.0;
    result = cross_product(&a, &b);
    check_vec("parallel vectors", result, (t_vec){0.0, 0.0, 0.0, 1});

    a.x = 2.0;
    a.y = 3.0;
    a.z = 4.0;
    b.x = 5.0;
    b.y = 6.0;
    b.z = 7.0;
    result = cross_product(&a, &b);
    check_vec("general cross product", result, (t_vec){-3.0, 6.0, -3.0, 1});

    b.x = NAN;
    result = cross_product(&a, &b);
    check_vec("cross product NaN vector", result, (t_vec){NAN, NAN, NAN, 1});
}

int main(void)
{
    test_scale_vec();
    test_add_vecs();
    test_sub_vecs();
    test_dot_product();
    test_cross_product();

    printf(BLUE "\n%d tests run, %d failed\n" RESET, tests_run, tests_failed);
    return (tests_failed == 0 ? 0 : 1);
}
