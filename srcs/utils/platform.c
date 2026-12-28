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

void	hide_mouse( t_game *g )
{
	(void)g;
	mlx_mouse_hide();
}

#else

void	warp_mouse( t_game *g, int x, int y )
{
	mlx_mouse_move(g->mlx, g->win, x, y);
}

void	hide_mouse( t_game *g )
{
	mlx_mouse_hide(g->mlx, g->win);
}

#endif
