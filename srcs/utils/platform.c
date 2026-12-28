/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   platform.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	These two take different arguments on each system
*/
#ifdef __APPLE__

void	warp_mouse( t_game *g, int x, int y )
{
	mlx_mouse_move(g->win, x, y);
}

void	capture_mouse( t_game *g, bool on )
{
	g->mouse_free = !on;
	if (on)
		mlx_mouse_hide();
	else
		mlx_mouse_show();
}

#else

void	warp_mouse( t_game *g, int x, int y )
{
	mlx_mouse_move(g->mlx, g->win, x, y);
}

void	capture_mouse( t_game *g, bool on )
{
	g->mouse_free = !on;
	if (on)
		mlx_mouse_hide(g->mlx, g->win);
	else
		mlx_mouse_show(g->mlx, g->win);
}

#endif
