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
	Where along the wall face the ray landed, 0 to 1
*/
static double	hit_position( t_game *g, t_ray *r )
{
	double	hit;

	if (r->hit_y)
		hit = g->pos.x + r->dist * r->dir.x;
	else
		hit = g->pos.y + r->dist * r->dir.y;
	return (hit - floor(hit));
}

/*
	Is there something to hit in the cell the ray just entered?
	Doors slide sideways: the ray goes through the open part, and
	the texture moves along with the rest
*/
static bool	is_blocked( t_game *g, t_ray *r, bool stop_at_doors )
{
	int	i;

	i = r->map.y * g->msize.x + r->map.x;
	r->cell = g->map[i];
	g->seen[i] = true;
	if (r->cell == FLOOR)
		return (false);
	r->hit = hit_position(g, r);
	if (r->cell == WALL || r->cell == ' ' || stop_at_doors)
		return (true);
	r->hit -= g->slide[i];
	return (r->hit >= 0);
}

/*
	Step cell by cell until something is hit
	https://lodev.org/cgtutor/raycasting.html
*/
t_ray	cast( t_game *g, t_vecd dir, bool stop_at_doors )
{
	t_ray	r;

	r.dir = dir;
	r.map = (t_vec){g->pos.x, g->pos.y};
	r.side.x = init_axis(g->pos.x, dir.x, &r.step.x, &r.delta.x);
	r.side.y = init_axis(g->pos.y, dir.y, &r.step.y, &r.delta.y);
	while (true)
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
		if (is_blocked(g, &r, stop_at_doors))
			return (r);
	}
}
