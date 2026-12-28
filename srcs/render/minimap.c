/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_rect( t_game *g, t_rect r, int color )
{
	int	x;
	int	y;

	y = fmax(r.y, 0) - 1;
	while (++y < r.y + r.h && y < WINSIZE_Y)
	{
		x = fmax(r.x, 0) - 1;
		while (++x < r.x + r.w && x < WINSIZE_X)
			g->frame.px[y * (g->frame.line / 4) + x] = color;
	}
}

/*
	In endless mode you only see where you've looked
*/
static void	draw_cells( t_game *g, int size )
{
	static int	colors[] = {DARK_PURPLE, PINK, GREEN, BLUE};
	int			i;

	i = -1;
	while (++i < g->msize.x * g->msize.y)
		if (g->map[i] != ' ' && (!g->level || g->seen[i]))
			draw_rect(g, (t_rect){i % g->msize.x * size,
				i / g->msize.x * size, size - 1, size - 1},
				colors[g->map[i] - FLOOR]);
}

/*
	Gems, hearts and the exit. Monsters are not shown, listen
*/
static void	draw_marks( t_game *g, int size )
{
	t_thing	*t;
	int		color;
	int		mark;

	mark = fmax(size / 3, 2);
	t = g->things - 1;
	while (++t < g->things + g->count)
	{
		if (t->type == T_MONSTER || (g->level && !g->seen[(int)t->pos.y
					* g->msize.x + (int)t->pos.x]))
			continue ;
		color = CYAN;
		if (t->type == T_HEART)
			color = RED;
		else if (t->type == T_EXIT)
			color = GREEN;
		draw_rect(g, (t_rect){t->pos.x * size - mark / 2,
			t->pos.y * size - mark / 2, mark, mark}, color);
	}
}

/*
	Big maps are drawn smaller, to leave room for the game
*/
void	draw_minimap( t_game *g )
{
	int	size;
	int	i;

	if (!g->show_map)
		return ;
	size = fmin(CELL_SIZE, fmin(MAP_W / g->msize.x, MAP_H / g->msize.y));
	size = fmax(size, 2);
	draw_cells(g, size);
	draw_marks(g, size);
	i = -1;
	while (++i < 5)
		draw_rect(g, (t_rect){(g->pos.x + g->dir.x * i * 0.2) * size - 1,
			(g->pos.y + g->dir.y * i * 0.2) * size - 1, 3, 3}, YELLOW);
}
