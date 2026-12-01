/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_cylinder.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykonka <ykonka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 19:20:33 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/12/01 06:10:19 by ykonka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "intersection.h"
#include "test.h"

void    test_cy_wall(void)
{
    t_ray       ray;
    t_object    obj;
    double      hit;

    /* Cylinder: center (0,0,20), axis (0,1,0), radius 5, height 20 */
    obj.pos.x = 0.0;
    obj.pos.y = 0.0;
    obj.pos.z = 20.0;
    obj.axis.x = 0.0;
    obj.axis.y = 1.0;
    obj.axis.z = 0.0;
    obj.radius = 5.0;
    obj.height = 20.0;
    obj.type = CYLINDER;

    /* Camera at (-50,0,20), looking along +x */
    ray.origin.x = -50.0;
    ray.origin.y = 0.0;
    ray.origin.z = 20.0;
    ray.norm_dir.x = 1.0;
    ray.norm_dir.y = 0.0;
    ray.norm_dir.z = 0.0;

    hit = get_cy_wall_hit_distance(&ray, &obj);
    printf("Wall test: hit = %f\n", hit);
    /* Expected: t = 45 (hits wall at x = -5) */
    if (hit > EPSILON && fabs(hit - 45.0) < 1e-3)
        printf(GREEN "PASS: wall hit at t = 45\n" RESET);
    else
        printf(RED "FAIL: expected 45, got %f\n" RESET, hit);
}

void    test_cy_top(void)
{
    t_ray       ray;
    t_object    obj;
    double      hit;

    /* Same cylinder */
    obj.pos.x = 0.0;
    obj.pos.y = 0.0;
    obj.pos.z = 20.0;
    obj.axis.x = 0.0;
    obj.axis.y = 1.0;
    obj.axis.z = 0.0;
    obj.radius = 5.0;
    obj.height = 20.0;
    obj.type = CYLINDER;

    /* Camera at (0,50,20), looking straight down */
    ray.origin.x = 0.0;
    ray.origin.y = 50.0;
    ray.origin.z = 20.0;
    ray.norm_dir.x = 0.0;
    ray.norm_dir.y = -1.0;
    ray.norm_dir.z = 0.0;

    hit = get_cy_ends_hit_distance(&ray, &obj, 0);  /* 0 = top */
    printf("Top cap test: hit = %f\n", hit);
    /* Expected: t = 40 (from y=50 down to y=10) */
    if (hit > EPSILON && fabs(hit - 40.0) < 1e-3)
        printf(GREEN "PASS: top cap hit at t = 40\n" RESET);
    else
        printf(RED "FAIL: expected 40, got %f\n" RESET, hit);
}

void    test_cy_bottom(void)
{
    t_ray       ray;
    t_object    obj;
    double      hit;

    /* Same cylinder */
    obj.pos.x = 0.0;
    obj.pos.y = 0.0;
    obj.pos.z = 20.0;
    obj.axis.x = 0.0;
    obj.axis.y = 1.0;
    obj.axis.z = 0.0;
    obj.radius = 5.0;
    obj.height = 20.0;
    obj.type = CYLINDER;

    /* Camera at (0,-50,20), looking straight up */
    ray.origin.x = 0.0;
    ray.origin.y = -50.0;
    ray.origin.z = 20.0;
    ray.norm_dir.x = 0.0;
    ray.norm_dir.y = 1.0;
    ray.norm_dir.z = 0.0;

    hit = get_cy_ends_hit_distance(&ray, &obj, 1);  /* 1 = bottom */
    printf("Bottom cap test: hit = %f\n", hit);
    /* Expected: t = 40 (from y=-50 up to y=-10) */
    if (hit > EPSILON && fabs(hit - 40.0) < 1e-3)
        printf(GREEN "PASS: bottom cap hit at t = 40\n" RESET);
    else
        printf(RED "FAIL: expected 40, got %f\n" RESET, hit);
}

void    test_cy_hit_distance(void)
{
    t_ray       ray;
    t_object    obj;
    double      hit;

    /* Same cylinder */
    obj.pos.x = 0.0;
    obj.pos.y = 0.0;
    obj.pos.z = 20.0;
    obj.axis.x = 0.0;
    obj.axis.y = 1.0;
    obj.axis.z = 0.0;
    obj.radius = 5.0;
    obj.height = 20.0;
    obj.type = CYLINDER;

    /* Camera at (-50,20,20), looking at an angle toward the cylinder */
    ray.origin.x = -50.0;
    ray.origin.y = 20.0;
    ray.origin.z = 20.0;
    ray.norm_dir.x = 0.5;
    ray.norm_dir.y = -0.2;
    ray.norm_dir.z = 0.85;
    normalize_vec(&ray.norm_dir);

    hit = get_cylinder_hit_distance(&ray, &obj);
    printf("Combined test: hit = %f\n", hit);
    /* Expected: whichever surface is closest wins */
    if (hit > EPSILON)
        printf(GREEN "PASS: combined hit at t = %f\n" RESET, hit);
    else
        printf(RED "FAIL: no hit found\n" RESET);
}

int main(void)
{
    test_cy_wall();
    test_cy_top();
    test_cy_bottom();
    test_cy_hit_distance();
    return (0);
}
