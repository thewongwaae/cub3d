/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nnorazma <nnorazma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/24 14:22:36 by nnorazma          #+#    #+#             */
/*   Updated: 2023/05/24 14:39:09 by nnorazma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Open or shut the door in the middle of the screen,
	if it's within reach
	Ignored during the boom, so holding the key doesn't flicker
*/
void	use_door( t_game *g )
{
	t_ray	ray;
	char	*cell;

	if (g->boom_end)
		return ;
	ray = cast(g, g->dir, FLOOR);
	if (ray.dist >= 1 || ray.cell == WALL)
		return ;
	cell = cell_at(g, ray.map.x, ray.map.y);
	if (*cell == DOOR_SHUT)
		*cell = DOOR_OPEN;
	else
		*cell = DOOR_SHUT;
	g->boom_end = now() + BOOM_TIME;
	play(g, THUD);
}
