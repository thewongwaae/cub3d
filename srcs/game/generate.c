/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   generate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Pseudo-random number from 0 to max - 1, the same seed always
	gives the same levels
*/
int	rnd( t_game *g, int max )
{
	g->seed = g->seed * 1103515245 + 12345;
	return ((g->seed >> 16) % max);
}

/*
	Put things on random floor cells, away from the player who
	starts in the top left corner
*/
static void	place( t_game *g, char thing, int count )
{
	int	i;

	while (count > 0)
	{
		i = rnd(g, g->msize.x * g->msize.y);
		if (g->raw[i] == FLOOR && i % g->msize.x + i / g->msize.x > 8)
		{
			g->raw[i] = thing;
			count--;
		}
	}
}

/*
	Doors go in corridors: walls on two sides, floor on the others
*/
static void	place_doors( t_game *g, int tries )
{
	char	*c;
	int		w;

	w = g->msize.x;
	while (tries--)
	{
		c = g->raw + 1 + rnd(g, w - 2) + w * (1 + rnd(g, g->msize.y - 2));
		if (*c == FLOOR && ((c[-1] == WALL && c[1] == WALL
					&& c[-w] == FLOOR && c[w] == FLOOR)
				|| (c[-w] == WALL && c[w] == WALL
					&& c[-1] == FLOOR && c[1] == FLOOR)))
			*c = DOOR_SHUT;
	}
}

/*
	Pick the walls, floor and ceiling of the level
*/
static void	set_theme( t_game *g )
{
	static char	*walls[4][4] = {{"textures/gilded_blackstone.xpm",
		"textures/basalt_top.xpm", "textures/gilded_blackstone.xpm",
		"textures/basalt_top.xpm"}, {"textures/budding_amethyst.xpm",
		"textures/chorus_flower.xpm", "textures/budding_amethyst.xpm",
		"textures/chorus_flower.xpm"}, {"textures/acacia_log.xpm",
		"textures/dirt_1.xpm", "textures/acacia_log.xpm",
		"textures/dirt_1.xpm"}, {"textures/march.xpm",
		"textures/stelle.xpm", "textures/dan_heng.xpm",
		"textures/seele.xpm"}};
	static int	floors[4] = {0X4A3B35, 0X3D2F57, 0X4F6B3A, 0X5A5F78};
	static int	ceilings[4] = {0X2A2530, 0X1C1433, 0X7FA8C9, 0X23283F};
	int			i;

	i = -1;
	while (++i < 4)
		g->paths[i] = walls[(g->level - 1) % 4][i];
	g->floor = floors[(g->level - 1) % 4];
	g->ceiling = ceilings[(g->level - 1) % 4];
}

/*
	Make the raw map of the current level, bigger and more
	dangerous each time. The exit is in the corner opposite of
	the player
*/
void	generate( t_game *g )
{
	int	size;

	size = fmin(11 + 2 * g->level, MAX_LEVEL_SIZE);
	g->msize = (t_vec){size, size};
	set_theme(g);
	dig_maze(g);
	place_doors(g, size * 2);
	g->raw[size + 1] = 'S';
	if (g->raw[size + 2] == FLOOR)
		g->raw[size + 1] = 'E';
	g->raw[(size - 1) * size - 2] = T_EXIT;
	place(g, T_GEM, fmin(2 + g->level, 10));
	place(g, T_MONSTER, fmin(1 + g->level, 20));
	place(g, T_HEART, 1 + g->level / 3);
}
