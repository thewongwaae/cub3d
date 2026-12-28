/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   maze.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Pick a random direction where the cell after next is still
	inside a wall, return the step to it or 0 if there is none
*/
static int	pick_way( t_game *g, int i )
{
	int	ways[4];
	int	count;
	int	x;
	int	y;

	x = i % g->msize.x;
	y = i / g->msize.x;
	count = 0;
	if (x > 2 && g->raw[i - 2] == WALL)
		ways[count++] = -1;
	if (x < g->msize.x - 3 && g->raw[i + 2] == WALL)
		ways[count++] = 1;
	if (y > 2 && g->raw[i - 2 * g->msize.x] == WALL)
		ways[count++] = -g->msize.x;
	if (y < g->msize.y - 3 && g->raw[i + 2 * g->msize.x] == WALL)
		ways[count++] = g->msize.x;
	if (count == 0)
		return (0);
	return (ways[rnd(g, count)]);
}

/*
	Walk randomly, digging every other cell, and go back when
	stuck. This reaches every cell with odd coordinates
*/
static void	dig_corridors( t_game *g )
{
	int	trail[MAX_LEVEL_SIZE * MAX_LEVEL_SIZE];
	int	last;
	int	way;

	last = 0;
	trail[0] = g->msize.x + 1;
	g->raw[trail[0]] = FLOOR;
	while (last >= 0)
	{
		way = pick_way(g, trail[last]);
		if (way == 0)
			last--;
		else
		{
			g->raw[trail[last] + way] = FLOOR;
			g->raw[trail[last] + 2 * way] = FLOOR;
			trail[last + 1] = trail[last] + 2 * way;
			last++;
		}
	}
}

static void	dig_room( t_game *g )
{
	t_rect	r;
	int		i;

	r.w = 2 + rnd(g, 4);
	r.h = 2 + rnd(g, 4);
	r.x = 1 + rnd(g, g->msize.x - r.w - 1);
	r.y = 1 + rnd(g, g->msize.y - r.h - 1);
	i = -1;
	while (++i < r.w * r.h)
		g->raw[(r.y + i / r.w) * g->msize.x + r.x + i % r.w] = FLOOR;
}

/*
	A maze with some rooms, and some walls knocked through so
	that there's more than one way to run
*/
void	dig_maze( t_game *g )
{
	int	i;
	int	x;
	int	y;

	g->raw = alloc(g->raw, g->msize.x * g->msize.y + 1);
	i = -1;
	while (++i < g->msize.x * g->msize.y)
		g->raw[i] = WALL;
	dig_corridors(g);
	i = -1;
	while (++i < 2 + g->level / 2)
		dig_room(g);
	i = -1;
	while (++i < g->msize.x)
	{
		x = 2 + 2 * rnd(g, (g->msize.x - 3) / 2);
		y = 1 + 2 * rnd(g, (g->msize.y - 1) / 2);
		g->raw[y * g->msize.x + x] = FLOOR;
	}
}
