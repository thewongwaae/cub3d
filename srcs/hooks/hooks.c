/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nnorazma <nnorazma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/06 17:11:51 by hwong             #+#    #+#             */
/*   Updated: 2023/05/23 19:33:57 by nnorazma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Set the state of a movement key (WASD and arrows)
*/
static void	set_key( int keycode, t_game *g, bool held )
{
	static int	codes[KEYS] = {KEY_W, KEY_S, KEY_A, KEY_D,
		KEY_LEFT, KEY_RIGHT};
	int			i;

	if (keycode == KEY_UP)
		keycode = codes[FORWARD];
	else if (keycode == KEY_DOWN)
		keycode = codes[BACKWARD];
	i = -1;
	while (++i < KEYS)
		if (keycode == codes[i])
			g->key[i] = held;
}

/*
	[ ] \	fov down, up, reset
	- = del	turn sensitivity down, up, reset
*/
int	key_down( int keycode, t_game *g )
{
	set_key(keycode, g, true);
	if (keycode == KEY_FOV_DOWN && g->fov > 15)
		g->fov--;
	else if (keycode == KEY_FOV_UP && g->fov < 120)
		g->fov++;
	else if (keycode == KEY_FOV_RESET)
		g->fov = DEFAULT_FOV;
	else if (keycode == KEY_SENS_DOWN && g->sens > 0.00002)
		g->sens /= 2;
	else if (keycode == KEY_SENS_UP && g->sens < 0.95)
		g->sens += 0.05;
	else if (keycode == KEY_SENS_RESET)
		g->sens = DEFAULT_SENS;
	else if (keycode == KEY_SPACE)
		use_door(g);
	else if (keycode == KEY_ESC)
		endgame(g);
	g->moved = true;
	return (0);
}

int	key_up( int keycode, t_game *g )
{
	set_key(keycode, g, false);
	return (0);
}

int	mouse_hook( int x, int y, t_game *g )
{
	static int	prev_x = -1;

	(void)y;
	if (prev_x != -1 && x != prev_x)
		rotate(g, (x - prev_x) * MOUSE_SENS);
	prev_x = x;
	return (0);
}

int	endgame( t_game *g )
{
	int	i;

	i = -1;
	while (++i < SOUNDS)
		if (g->sound[i] > 0)
			kill(g->sound[i], SIGTERM);
	mlx_destroy_window(g->mlx, g->win);
	exit(0);
}
