/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rad.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 11:53:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/08 16:32:43 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// converts angle from radian to degree
double	ft_deg(double angle)
{
	return (angle * 180 / M_PI);
}

// converts angle from degree to radian
double	ft_rad(double angle)
{
	return (angle * M_PI / 180);
}
