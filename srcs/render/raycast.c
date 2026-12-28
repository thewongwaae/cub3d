/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/18 16:41:04 by hwong             #+#    #+#             */
/*   Updated: 2023/05/23 15:23:19 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Prepare one axis of the ray: which way it steps, the ray
	length per cell and the length to the first cell border
*/
static double	init_axis( double pos, double dir, int *step, double *delta )
{
	*step = 1;
	*delta = 1e30;
	if (dir != 0)
		*delta = fabs(1.0 / dir);
	if (dir >= 0)
		return ((floor(pos) + 1.0 - pos) * *delta);
	*step = -1;
	return ((pos - floor(pos)) * *delta);
}

/*
	Step cell by cell until something other than floor or the
	given passable cell is hit
	https://lodev.org/cgtutor/raycasting.html
*/
t_ray	cast( t_game *g, t_vecd dir, char passable )
{
	t_ray	r;

	r.dir = dir;
	r.map = (t_vec){g->pos.x, g->pos.y};
	r.side.x = init_axis(g->pos.x, dir.x, &r.step.x, &r.delta.x);
	r.side.y = init_axis(g->pos.y, dir.y, &r.step.y, &r.delta.y);
	r.cell = FLOOR;
	while (r.cell == FLOOR || r.cell == passable)
	{
		r.hit_y = r.side.x >= r.side.y;
		if (r.hit_y)
		{
			r.dist = r.side.y;
			r.side.y += r.delta.y;
			r.map.y += r.step.y;
		}
		else
		{
			r.dist = r.side.x;
			r.side.x += r.delta.x;
			r.map.x += r.step.x;
		}
		r.cell = *cell_at(g, r.map.x, r.map.y);
	}
	return (r);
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
	double		hit;

	if (r->hit_y)
	{
		hit = g->pos.x + r->dist * r->dir.x;
		tex = &g->tex[NORTH + (r->step.y == 1)];
	}
	else
	{
		hit = g->pos.y + r->dist * r->dir.y;
		tex = &g->tex[WEST + (r->step.x == 1)];
	}
	if (r->cell == DOOR_SHUT)
		tex = &g->tex[DOOR];
	col.px = tex->px + (int)((hit - floor(hit)) * tex->w) * tex->h;
	col.h = tex->h;
	col.step = ((long)tex->h << 32) / height + 1;
	col.pos = (height / 2 - WINSIZE_Y / 2) * col.step;
	return (col);
}

/*
	Draw ceiling, walls and floor row by row: the frame is
	stored in rows, so this is much faster than by column
*/
static void	draw_columns( t_game *g, t_column *cols )
{
	unsigned int	*dst;
	int				x;
	int				y;
	int				row;

	y = -1;
	while (++y < WINSIZE_Y)
	{
		dst = g->frame.px + y * (g->frame.line / 4);
		x = -1;
		while (++x < WINSIZE_X)
		{
			row = cols[x].pos >> 32;
			if (row < 0)
				dst[x] = g->ceiling;
			else if (row < cols[x].h)
				dst[x] = cols[x].px[row];
			else
				dst[x] = g->floor;
			cols[x].pos += cols[x].step;
		}
	}
}

void	raycast( t_game *g )
{
	static t_column	cols[WINSIZE_X];
	t_ray			r;
	double			zoom;
	double			cam;
	int				x;

	zoom = tan(g->fov * M_PI / 360);
	x = -1;
	while (++x < WINSIZE_X)
	{
		cam = (2.0 * x / WINSIZE_X - 1.0) * zoom;
		r = cast(g, (t_vecd){g->dir.x - g->dir.y * cam,
				g->dir.y + g->dir.x * cam}, DOOR_OPEN);
		cols[x] = get_column(g, &r,
				fmax(WINSIZE_Y / (fmax(r.dist, 0.001) * zoom), 1));
	}
	draw_columns(g, cols);
}
