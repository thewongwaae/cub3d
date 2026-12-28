/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Turn and look up or down with the mouse
	Close to the window's edge the pointer is sent back to the
	middle, so that you can keep turning. prev is then unknown
	until the next event
	A free mouse does nothing here
*/
int	mouse_hook( int x, int y, t_game *g )
{
	static t_vec	prev = {-1, -1};

	if (prev.x != -1 && !g->mouse_free && g->state == PLAYING)
	{
		rotate(g, (x - prev.x) * MOUSE_SENS);
		g->pitch = fmax(-MAX_PITCH, fmin(MAX_PITCH, g->pitch + prev.y - y));
	}
	prev = (t_vec){x, y};
	if (g->mouse_free)
		prev.x = -1;
	else if (g->state == PLAYING && (x < 100 || y < 100 || x > WINSIZE_X - 100
			|| y > WINSIZE_Y - 100))
	{
		warp_mouse(g, WINSIZE_X / 2, WINSIZE_Y / 2);
		prev.x = -1;
	}
	return (0);
}

int	click_hook( int button, int x, int y, t_game *g )
{
	(void)x;
	(void)y;
	if (button == 1)
		shoot(g);
	return (0);
}
