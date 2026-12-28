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
	Ignored while the door slides, so holding the key doesn't
	flicker. No boom in your face while monsters are around
*/
void	use_door( t_game *g )
{
	t_ray	ray;
	char	*cell;

	ray = cast(g, g->dir, true);
	if (ray.dist >= 1.5 || ray.cell == WALL)
		return ;
	cell = cell_at(g, ray.map.x, ray.map.y);
	if (g->slide[cell - g->map] != (*cell == DOOR_OPEN))
		return ;
	if (*cell == DOOR_SHUT)
		*cell = DOOR_OPEN;
	else
		*cell = DOOR_SHUT;
	if (!g->count)
		g->boom_end = now() + BOOM_TIME;
	play(g, THUD);
}

/*
	Slide every door towards open (1) or shut (0)
*/
void	slide_doors( t_game *g, double dt )
{
	double	goal;
	int		i;

	i = -1;
	while (++i < g->msize.x * g->msize.y)
	{
		goal = (g->map[i] == DOOR_OPEN);
		if (g->slide[i] == goal)
			continue ;
		if (goal == 1)
			g->slide[i] = fmin(g->slide[i] + DOOR_SPEED * dt, 1);
		else
			g->slide[i] = fmax(g->slide[i] - DOOR_SPEED * dt, 0);
		g->moved = true;
	}
}
