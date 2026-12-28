/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/18 19:14:42 by hwong             #+#    #+#             */
/*   Updated: 2023/05/24 16:44:55 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_square( t_game *g, t_vec pos, int size, int color )
{
	int	x;
	int	y;

	y = pos.y - 1;
	while (++y < pos.y + size && y < WINSIZE_Y)
	{
		x = pos.x - 1;
		while (++x < pos.x + size && x < WINSIZE_X)
			g->frame.px[y * (g->frame.line / 4) + x] = color;
	}
}

static void	draw_minimap( t_game *g )
{
	static int	colors[] = {DARK_PURPLE, PINK, GREEN, BLUE};
	int			i;

	i = -1;
	while (++i < g->msize.x * g->msize.y)
		if (g->map[i] != ' ')
			draw_square(g, (t_vec){i % g->msize.x * CELL_SIZE,
				i / g->msize.x * CELL_SIZE}, CELL_SIZE - 1,
				colors[g->map[i] - FLOOR]);
	draw_square(g, (t_vec){g->pos.x * CELL_SIZE, g->pos.y * CELL_SIZE},
		PLAYER_SIZE, YELLOW);
}

/*
	The window was covered or resized, draw it again
*/
int	expose_hook( t_game *g )
{
	g->moved = true;
	return (0);
}

/*
	Called by mlx as often as it can
	Move by the time that passed, so that speed doesn't depend
	on the frame rate, and redraw only when something changed
*/
int	update( t_game *g )
{
	double	time;

	time = now();
	if (time - g->last < FRAME_TIME)
		return (usleep(1000));
	play(g, MUSIC);
	move(g, fmin(time - g->last, 0.1) * STEPS_PER_SEC);
	g->last = time;
	if (g->boom_end && time >= g->boom_end)
	{
		g->boom_end = 0;
		g->moved = true;
	}
	if (!g->moved)
		return (0);
	g->moved = false;
	raycast(g);
	draw_minimap(g);
	mlx_put_image_to_window(g->mlx, g->win, g->frame.mlx_img, 0, 0);
	if (g->boom_end)
		mlx_put_image_to_window(g->mlx, g->win, g->tex[ROCK].mlx_img, 0, 0);
	return (0);
}
