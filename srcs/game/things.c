/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   things.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	hurt_player( t_game *g )
{
	g->hp = fmax(g->hp - BITE, 0);
	g->hurt_end = g->clock + 0.25;
	play(g, HURT);
	if (g->hp == 0)
		g->state = DEAD;
}

/*
	Return true when the thing is used up
*/
static bool	touch( t_game *g, t_thing *t )
{
	if (t->type == T_MONSTER || (t->type == T_HEART && g->hp == MAX_HP))
		return (false);
	if (t->type == T_EXIT)
	{
		if (g->gems < g->gems_total && now() > g->message_end)
			say(g, "THE PORTAL NEEDS EVERY GEM", 2);
		return (false);
	}
	if (t->type == T_HEART)
		g->hp = fmin(g->hp + 35, MAX_HP);
	else if (++g->gems == g->gems_total)
		say(g, "THE PORTAL IS OPEN", 3);
	play(g, PICKUP);
	return (true);
}

/*
	A map with gems but no exit is won with the last gem
*/
static bool	is_finished( t_game *g )
{
	bool	has_exit;
	int		i;

	if (g->gems < g->gems_total)
		return (false);
	has_exit = false;
	i = -1;
	while (++i < g->count)
	{
		if (g->things[i].type != T_EXIT)
			continue ;
		has_exit = true;
		if (hypot(g->things[i].pos.x - g->pos.x,
				g->things[i].pos.y - g->pos.y) < 0.5)
			return (true);
	}
	return (!has_exit && g->gems_total);
}

/*
	One moment of the game, on maps that have things
*/
void	play_things( t_game *g, double dt )
{
	int	i;

	g->clock += dt;
	if (g->key[FIRE])
		shoot(g);
	move_monsters(g, dt);
	i = -1;
	while (++i < g->count)
		if (hypot(g->things[i].pos.x - g->pos.x,
				g->things[i].pos.y - g->pos.y) < 0.5
			&& touch(g, &g->things[i]))
			g->things[i--] = g->things[--g->count];
	if (g->state == PLAYING && is_finished(g))
		next_level(g);
	g->moved = true;
}
