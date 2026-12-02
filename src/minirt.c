/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaminikonka <yaminikonka@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:00:46 by yaminikonka       #+#    #+#             */
/*   Updated: 2026/12/02 16:08:32 by yaminikonka      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "minirt.h"

char* get_error_status(t_error code)
{
    char* status_str;
    switch (code)
    {
        case (0):
            status_str = "WINDOW_CONFIG_FAIL";
            break;
        case (1):
            status_str = "WINDOW_CONFIG_SUCCESS";
            break;
        case (2):
            status_str = "VEC_NAN";
            break;
        case (3):
            status_str = "VEC_VALID";
            break;
        case (4):
            status_str = "VEC_OPS_FAIL";
            break;
        case (5):
            status_str = "VEC_OPS_SUCCESS";
            break;
        case (6):
            status_str = "RAY_DIRECT_FAIL";
            break;
        case (7):
            status_str = "RAY_DIRECT_SUCCESS";
            break;
        case (8):
            status_str = "RAY_HIT_FAIL";
            break;
        case (9):
            status_str = "RAY_HIT_SUCCESS";
            break;
        case (10):
            status_str = "RAY_INTERSECTION_FAIL";
            break;
        case (11):
            status_str = "RAY_INTERSECTION_SUCCESS";
            break;
        default:
            status_str = "INVALID_CODE";
    }
}
