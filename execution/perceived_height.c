/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perceived_height.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 09:40:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/08 10:54:55 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double	perceived_height(double wall_distance)
{
	return ((wall_size) * ((wall_size) / wall_distance));
}
