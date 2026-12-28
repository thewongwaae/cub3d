/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	visit( t_game *g, int cell, int steps, int last )
{
	if (g->path[cell] != -1
		|| (g->map[cell] != FLOOR && g->map[cell] != DOOR_OPEN))
		return (last);
	g->path[cell] = steps;
	g->queue[last] = cell;
	return (last + 1);
}

/*
	Fill path with the number of steps from each cell to the
	player, or -1 where walls or shut doors are in the way
	Monsters only need to walk towards a lower number
*/
void	find_paths( t_game *g )
{
	int	first;
	int	last;
	int	i;

	i = -1;
	while (++i < g->msize.x * g->msize.y)
		g->path[i] = -1;
	i = (int)g->pos.y * g->msize.x + (int)g->pos.x;
	g->path[i] = 0;
	g->queue[0] = i;
	first = 0;
	last = 1;
	while (first < last)
	{
		i = g->queue[first++];
		last = visit(g, i - 1, g->path[i] + 1, last);
		last = visit(g, i + 1, g->path[i] + 1, last);
		last = visit(g, i - g->msize.x, g->path[i] + 1, last);
		last = visit(g, i + g->msize.x, g->path[i] + 1, last);
	}
}
