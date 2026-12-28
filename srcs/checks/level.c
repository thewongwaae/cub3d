/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   level.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_player( t_game *g, char *cell, int x, int y )
{
	if (g->pos.x)
		die("More than 1 player");
	g->pos = (t_vecd){x + 0.5, y + 0.5};
	g->dir.x = (*cell == 'E') - (*cell == 'W');
	g->dir.y = (*cell == 'S') - (*cell == 'N');
	*cell = FLOOR;
}

static void	add_thing( t_game *g, char *cell, int x, int y )
{
	t_thing	thing;

	if (*cell != T_GEM && *cell != T_HEART && *cell != T_MONSTER
		&& *cell != T_EXIT)
		die("Unknown character in map");
	if (g->count == MAX_THINGS)
		die("Too many things in map");
	thing = (t_thing){.type = *cell, .pos = {x + 0.5, y + 0.5}};
	thing.hp = 2 + g->level / 4;
	g->things[g->count++] = thing;
	g->gems_total += (*cell == T_GEM);
	*cell = FLOOR;
}

/*
	The map is closed when no cell you can stand in touches
	the outside
*/
static void	check_cell( t_game *g, int x, int y )
{
	char	*cell;

	cell = cell_at(g, x, y);
	if (*cell == ' ' || *cell == WALL)
		return ;
	if (x == 0 || y == 0 || x == g->msize.x - 1 || y == g->msize.y - 1
		|| cell[-1] == ' ' || cell[1] == ' '
		|| cell[-g->msize.x] == ' ' || cell[g->msize.x] == ' ')
		die("Map leaks");
	if (*cell == 'N' || *cell == 'S' || *cell == 'W' || *cell == 'E')
		set_player(g, cell, x, y);
	else if (*cell < FLOOR || *cell > DOOR_OPEN)
		add_thing(g, cell, x, y);
	else if (*cell == DOOR_OPEN)
		g->slide[y * g->msize.x + x] = 1;
}

static void	reset_level( t_game *g, int size )
{
	g->map = alloc(g->map, size);
	g->slide = alloc(g->slide, size * sizeof(double));
	g->path = alloc(g->path, size * sizeof(int));
	g->queue = alloc(g->queue, size * sizeof(int));
	g->seen = alloc(g->seen, size * sizeof(bool));
	g->pos = (t_vecd){0, 0};
	g->count = 0;
	g->gems = 0;
	g->gems_total = 0;
	g->pitch = 0;
	g->hurt_end = 0;
	g->state = PLAYING;
	g->moved = true;
}

/*
	Set up a fresh copy of the raw map: player, things, doors
*/
void	start_level( t_game *g )
{
	int	size;
	int	i;

	size = g->msize.x * g->msize.y;
	reset_level(g, size + 1);
	i = -1;
	while (++i < size)
		g->map[i] = g->raw[i];
	i = -1;
	while (++i < size)
		check_cell(g, i % g->msize.x, i / g->msize.x);
	if (!g->pos.x)
		die("Player where");
	if (g->level)
		say(g, "FIND THE GEMS, THEN THE PORTAL", 4);
	else if (g->gems_total)
		say(g, "COLLECT EVERY GEM", 4);
}
