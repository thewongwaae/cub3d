/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nnorazma <nnorazma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/06 17:11:56 by hwong             #+#    #+#             */
/*   Updated: 2023/05/24 15:43:39 by nnorazma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_mlx( t_game *g )
{
	int	bpp;
	int	endian;

	g->mlx = mlx_init();
	if (!g->mlx)
		die("Cannot start mlx");
	load_textures(g);
	g->win = mlx_new_window(g->mlx, WINSIZE_X, WINSIZE_Y, "cub3D");
	g->frame.mlx_img = mlx_new_image(g->mlx, WINSIZE_X, WINSIZE_Y);
	if (!g->win || !g->frame.mlx_img)
		die("Cannot open window");
	g->frame.px = (unsigned int *)mlx_get_data_addr(g->frame.mlx_img,
			&bpp, &g->frame.line, &endian);
}

int	main( int ac, char **av )
{
	static t_game	g = {.fov = DEFAULT_FOV, .sens = DEFAULT_SENS,
		.moved = true};

	if (ac != 2)
		die("Usage: ./cub3D map.cub");
	parse_mapfile(av[1], &g);
	init_mlx(&g);
	mlx_hook(g.win, 2, (1L << 0), key_down, &g);
	mlx_hook(g.win, 3, (1L << 1), key_up, &g);
	mlx_hook(g.win, 6, (1L << 6), mouse_hook, &g);
	mlx_hook(g.win, 12, (1L << 15), expose_hook, &g);
	mlx_hook(g.win, 17, (1L << 17), endgame, &g);
	mlx_loop_hook(g.mlx, update, &g);
	mlx_loop(g.mlx);
	return (0);
}
