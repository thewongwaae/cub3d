/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   levels.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	say( t_game *g, char *message, double seconds )
{
	g->message = message;
	g->message_end = now() + seconds;
}

/*
	Start from the first generated level
*/
void	new_run( t_game *g )
{
	g->level = 1;
	generate(g);
	start_level(g);
}

/*
	After dying, winning or giving up: the same map again, or a
	new run in endless mode
*/
void	restart( t_game *g )
{
	g->hp = MAX_HP;
	g->kills = 0;
	g->clock = 0;
	g->next_shot = 0;
	if (!g->level)
		return (start_level(g));
	new_run(g);
	load_walls(g);
}

/*
	Step into the portal. Hand-made maps end here
*/
void	next_level( t_game *g )
{
	play(g, WARP);
	if (!g->level)
	{
		g->state = WON;
		return ;
	}
	g->level++;
	g->hp = fmin(g->hp + 20, MAX_HP);
	generate(g);
	start_level(g);
	load_walls(g);
}
