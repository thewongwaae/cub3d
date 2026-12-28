/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monsters.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Where to walk: straight to the player from the same cell or
	the one next to it, else the middle of the next cell
*/
static t_vecd	next_stop( t_game *g, int cell )
{
	int	steps;

	steps = g->path[cell] - 1;
	if (steps <= 0)
		return (g->pos);
	if (g->path[cell - 1] == steps)
		cell--;
	else if (g->path[cell + 1] == steps)
		cell++;
	else if (g->path[cell - g->msize.x] == steps)
		cell -= g->msize.x;
	else
		cell += g->msize.x;
	return ((t_vecd){cell % g->msize.x + 0.5, cell / g->msize.x + 0.5});
}

static void	walk( t_game *g, t_thing *m, t_vecd goal, double dt )
{
	double	dist;
	double	step;

	dist = hypot(goal.x - m->pos.x, goal.y - m->pos.y);
	step = fmin(1.1 + g->level * 0.05, 1.8) * dt;
	if (dist <= step)
		m->pos = goal;
	else
	{
		m->pos.x += (goal.x - m->pos.x) / dist * step;
		m->pos.y += (goal.y - m->pos.y) / dist * step;
	}
}

static void	bite( t_game *g, t_thing *m )
{
	if (g->clock < m->next_bite)
		return ;
	m->next_bite = g->clock + 0.9;
	hurt_player(g);
}

/*
	Monsters wake up when the player is a few steps away, or when
	they get shot, and never give up after that
*/
void	move_monsters( t_game *g, double dt )
{
	t_thing	*m;
	int		cell;

	find_paths(g);
	m = g->things - 1;
	while (++m < g->things + g->count)
	{
		cell = (int)m->pos.y * g->msize.x + (int)m->pos.x;
		if (m->type != T_MONSTER || g->path[cell] == -1)
			continue ;
		if (!m->awake && g->path[cell] < SIGHT)
		{
			m->awake = true;
			play(g, ALERT);
		}
		if (g->path[cell] < 2 && hypot(m->pos.x - g->pos.x,
				m->pos.y - g->pos.y) < 0.6)
			bite(g, m);
		else if (m->awake && g->clock > m->hurt_end)
			walk(g, m, next_stop(g, cell), dt);
	}
}
