/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shoot.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Find the closest monster in the crosshair, with no wall or
	door before it
*/
static int	find_target( t_game *g )
{
	t_vecd	to;
	double	reach;
	double	depth;
	int		target;
	int		i;

	target = -1;
	reach = cast(g, g->dir, false).dist;
	i = -1;
	while (++i < g->count)
	{
		to.x = g->things[i].pos.x - g->pos.x;
		to.y = g->things[i].pos.y - g->pos.y;
		depth = to.x * g->dir.x + to.y * g->dir.y;
		if (g->things[i].type == T_MONSTER && depth > 0 && depth < reach
			&& fabs(to.y * g->dir.x - to.x * g->dir.y) < 0.32)
		{
			reach = depth;
			target = i;
		}
	}
	return (target);
}

void	shoot( t_game *g )
{
	t_thing	*m;
	int		i;

	if (!g->count || g->state != PLAYING || g->clock < g->next_shot)
		return ;
	g->next_shot = g->clock + SHOT_TIME;
	play(g, SHOT);
	i = find_target(g);
	if (i == -1)
		return ;
	m = &g->things[i];
	m->awake = true;
	m->hurt_end = g->clock + 0.2;
	if (--m->hp > 0)
		return ;
	*m = g->things[--g->count];
	g->kills++;
	play(g, SPLAT);
}
