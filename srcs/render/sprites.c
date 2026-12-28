/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Put things in camera space, then sort them from far to near
*/
static void	sort_things( t_game *g )
{
	t_thing	t;
	int		i;
	int		j;

	i = -1;
	while (++i < g->count)
	{
		t = g->things[i];
		t.depth = (t.pos.x - g->pos.x) * g->dir.x
			+ (t.pos.y - g->pos.y) * g->dir.y;
		t.side = (t.pos.y - g->pos.y) * g->dir.x
			- (t.pos.x - g->pos.x) * g->dir.y;
		j = i - 1;
		while (j >= 0 && g->things[j].depth < t.depth)
		{
			g->things[j + 1] = g->things[j];
			j--;
		}
		g->things[j + 1] = t;
	}
}

/*
	r is the sprite on screen. Only the part on screen is visited,
	and only the columns where no wall is closer
*/
static void	draw_sprite( t_game *g, t_img *tex, t_rect r, t_thing *t )
{
	unsigned int	*col;
	unsigned int	px;
	int				light;
	int				x;
	int				y;

	light = light_at(g, t->depth);
	if (g->clock < t->hurt_end)
		light = 256;
	x = fmax(r.x, 0) - 1;
	while (++x < WINSIZE_X && x < r.x + r.w)
	{
		if (g->cols[x].dist < t->depth)
			continue ;
		col = tex->px + (long)(x - r.x) * tex->w / r.w * tex->h;
		y = fmax(r.y, 0) - 1;
		while (++y < WINSIZE_Y && y < r.y + r.h)
		{
			px = col[(long)(y - r.y) * tex->h / r.h];
			if (px != SEE_THROUGH && g->clock < t->hurt_end)
				px = WHITE;
			if (px != SEE_THROUGH)
				g->frame.px[y * (g->frame.line / 4) + x] = shade(px, light);
		}
	}
}

/*
	Monsters stand on the floor, gems and hearts float
*/
static void	draw_thing( t_game *g, t_thing *t, t_img *tex, double size )
{
	t_rect	r;
	double	cell;
	double	up;

	cell = WINSIZE_Y / (t->depth * tan(g->fov * M_PI / 360));
	up = size - 0.5;
	if (t->type == T_GEM || t->type == T_HEART)
		up = 0.04 * sin(g->clock * 3 + t->pos.x);
	r.h = fmax(cell * size, 1);
	r.w = fmax(cell * size * WINSIZE_X / WINSIZE_Y / 2, 1);
	r.x = WINSIZE_X / 2 * (1 + t->side / t->depth
			/ tan(g->fov * M_PI / 360)) - r.w / 2;
	r.y = g->horizon - cell * up;
	if (t->type == T_GEM || t->type == T_HEART)
		r.y -= r.h / 2;
	draw_sprite(g, tex, r, t);
}

void	draw_things( t_game *g )
{
	t_thing	*t;

	sort_things(g);
	t = g->things - 1;
	while (++t < g->things + g->count)
	{
		if (t->depth < 0.15)
			continue ;
		if (t->type == T_GEM)
			draw_thing(g, t, &g->tex[GEM], 0.3);
		else if (t->type == T_HEART)
			draw_thing(g, t, &g->tex[HEART], 0.3);
		else if (t->type == T_EXIT)
			draw_thing(g, t, &g->tex[PORTAL], 0.95);
		else
			draw_thing(g, t, &g->tex[MONSTER_1
				+ (t->awake && (int)(g->clock * 6) % 2)], 0.75);
	}
}
