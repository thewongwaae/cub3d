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

/*
	The window was covered or resized, draw it again
*/
int	expose_hook( t_game *g )
{
	g->moved = true;
	return (0);
}

static void	draw( t_game *g )
{
	g->moved = false;
	raycast(g);
	draw_things(g);
	draw_minimap(g);
	draw_hud(g);
	mlx_put_image_to_window(g->mlx, g->win, g->frame.mlx_img, 0, 0);
	if (g->boom_end)
		mlx_put_image_to_window(g->mlx, g->win, g->tex[ROCK].mlx_img, 0, 0);
}

/*
	Let some time pass in the game
*/
static void	play_moment( t_game *g, double dt )
{
	if (g->state != PLAYING)
		return ;
	move(g, dt * STEPS_PER_SEC);
	slide_doors(g, dt);
	if (g->count)
		play_things(g, dt);
}

/*
	Called by mlx as often as it can
	Everything moves by the time that passed, so that speed
	doesn't depend on the frame rate. Redraw only when something
	changed
*/
int	update( t_game *g )
{
	double	time;

	time = now();
	if (time - g->last < FRAME_TIME)
		return (usleep(1000));
	play(g, MUSIC);
	play_moment(g, fmin(time - g->last, 0.1));
	g->last = time;
	if (g->boom_end && time >= g->boom_end)
	{
		g->boom_end = 0;
		g->moved = true;
	}
	if (g->moved)
		draw(g);
	return (0);
}
