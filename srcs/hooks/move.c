/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/24 15:28:59 by hwong             #+#    #+#             */
/*   Updated: 2023/05/24 15:29:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	rotate( t_game *g, double angle )
{
	g->dir = (t_vecd){g->dir.x * cos(angle) - g->dir.y * sin(angle),
		g->dir.x * sin(angle) + g->dir.y * cos(angle)};
	g->moved = true;
}

/*
	Bumping into walls sets off the alert, except where there are
	monsters: there it means that one saw you
*/
static void	bump( t_game *g )
{
	if (!g->count)
		play(g, ALERT);
}

static bool	is_walkable( t_game *g, double x, double y )
{
	char	cell;

	cell = *cell_at(g, x, y);
	return (cell == FLOOR || (cell == DOOR_OPEN
			&& g->slide[(int)y * g->msize.x + (int)x] > 0.6));
}

/*
	Apply every held key for the given number of steps
	Each axis moves on its own, so walls are slid along and
	diagonal gaps can't be slipped through
*/
void	move( t_game *g, double steps )
{
	double	ahead;
	double	side;
	t_vecd	new;

	if (g->key[TURN_L] != g->key[TURN_R])
		rotate(g, (g->key[TURN_R] - g->key[TURN_L]) * g->sens * steps);
	steps *= 1 + g->key[SPRINT] * (SPRINT_SPEED - 1);
	ahead = (g->key[FORWARD] - g->key[BACKWARD]) * STEP_SIZE * steps;
	side = (g->key[STRAFE_R] - g->key[STRAFE_L]) * STEP_SIZE * steps;
	if (ahead == 0 && side == 0)
		return ;
	new.x = g->pos.x + g->dir.x * ahead - g->dir.y * side;
	new.y = g->pos.y + g->dir.y * ahead + g->dir.x * side;
	g->bob += steps * 0.3;
	if (is_walkable(g, new.x, g->pos.y))
		g->pos.x = new.x;
	if (is_walkable(g, g->pos.x, new.y))
		g->pos.y = new.y;
	if (g->pos.x != new.x || g->pos.y != new.y)
		bump(g);
	g->moved = true;
}
