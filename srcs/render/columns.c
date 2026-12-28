/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   columns.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Multiply a color by light / 256
*/
unsigned int	shade( unsigned int color, int light )
{
	return ((((color & 0XFF00FF) * light >> 8) & 0XFF00FF)
		| (((color & 0XFF00) * light >> 8) & 0XFF00));
}

/*
	Things get darker with distance. A shot lights up the place
*/
int	light_at( t_game *g, double dist )
{
	double	dark;

	if (!g->lights)
		return (256);
	dark = 0.035;
	if (g->clock < g->next_shot - SHOT_TIME * 0.7)
		dark = 0.006;
	return (fmax(256 / (1 + dist * dist * dark), 14));
}

/*
	Pick the texture for the wall face, and the column of it
	where the ray landed
	pos is the texture row in 32.32 fixed point. It is negative
	above the wall and past the texture below it, so only rows on
	screen are visited, however close the wall is
*/
static t_column	get_column( t_game *g, t_ray *r, int height )
{
	t_column	col;
	t_img		*tex;

	if (r->cell != WALL)
		tex = &g->tex[DOOR];
	else if (r->hit_y)
		tex = &g->tex[NORTH + (r->step.y == 1)];
	else
		tex = &g->tex[WEST + (r->step.x == 1)];
	col.px = tex->px + (int)(r->hit * tex->w) * tex->h;
	col.h = tex->h;
	col.step = ((long)tex->h << 32) / height + 1;
	col.pos = (height / 2 - g->horizon) * col.step;
	col.dist = r->dist;
	col.light = light_at(g, r->dist);
	return (col);
}

/*
	Draw ceiling, walls and floor row by row: the frame is
	stored in rows, so this is much faster than by column
*/
void	draw_columns( t_game *g )
{
	unsigned int	*dst;
	int				light;
	int				x;
	int				y;
	int				row;

	y = -1;
	while (++y < WINSIZE_Y)
	{
		dst = g->frame.px + y * (g->frame.line / 4);
		light = light_at(g, WINSIZE_Y / 2.0 / (abs(y - g->horizon) + 1)
				/ tan(g->fov * M_PI / 360));
		x = -1;
		while (++x < WINSIZE_X)
		{
			row = g->cols[x].pos >> 32;
			g->cols[x].pos += g->cols[x].step;
			if (row < 0)
				dst[x] = shade(g->ceiling, light);
			else if (row < g->cols[x].h)
				dst[x] = shade(g->cols[x].px[row], g->cols[x].light);
			else
				dst[x] = shade(g->floor, light);
		}
	}
}

void	raycast( t_game *g )
{
	t_ray	r;
	double	zoom;
	double	cam;
	int		x;

	zoom = tan(g->fov * M_PI / 360);
	g->horizon = WINSIZE_Y / 2 + g->pitch + 7 * sin(g->bob);
	x = -1;
	while (++x < WINSIZE_X)
	{
		cam = (2.0 * x / WINSIZE_X - 1.0) * zoom;
		r = cast(g, (t_vecd){g->dir.x - g->dir.y * cam,
				g->dir.y + g->dir.x * cam}, false);
		g->cols[x] = get_column(g, &r,
				fmax(WINSIZE_Y / (fmax(r.dist, 0.001) * zoom), 1));
	}
	draw_columns(g);
}
