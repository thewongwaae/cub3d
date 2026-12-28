/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/06 17:11:42 by hwong             #+#    #+#             */
/*   Updated: 2023/05/17 18:23:26 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Find the widest line and the number of lines
	Only the end of the file may have empty lines
*/
static void	measure_map( char *s, t_game *g )
{
	int	width;

	while (*s && *s != '\n')
	{
		width = 0;
		while (s[width] && s[width] != '\n')
			width++;
		if (width > g->msize.x)
			g->msize.x = width;
		g->msize.y++;
		s += width + (s[width] == '\n');
	}
	while (*s == '\n')
		s++;
	if (*s)
		die("Newline in map");
}

static void	set_player( t_game *g, char *cell, int x, int y )
{
	if (g->pos.x)
		die("More than 1 player");
	g->pos = (t_vecd){x + 0.5, y + 0.5};
	g->dir.x = (*cell == 'E') - (*cell == 'W');
	g->dir.y = (*cell == 'S') - (*cell == 'N');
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
		die("Unknown character in map");
}

/*
	Copy the map into a rectangle, padding short lines with
	spaces, then check it
*/
void	load_map( char *s, t_game *g )
{
	int	i;

	measure_map(s, g);
	g->map = malloc(g->msize.x * g->msize.y + 1);
	if (!g->map)
		die("Out of memory");
	i = -1;
	while (++i < g->msize.x * g->msize.y)
	{
		g->map[i] = ' ';
		if (*s && *s != '\n')
			g->map[i] = *s++;
		if (*s == '\n' && (i + 1) % g->msize.x == 0)
			s++;
	}
	i = -1;
	while (++i < g->msize.x * g->msize.y)
		check_cell(g, i % g->msize.x, i / g->msize.x);
	if (!g->pos.x)
		die("Player where");
}
