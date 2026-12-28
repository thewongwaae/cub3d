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
	load_walls(g);
	load_textures(g);
	g->win = mlx_new_window(g->mlx, WINSIZE_X, WINSIZE_Y, "cub3D");
	g->frame.mlx_img = mlx_new_image(g->mlx, WINSIZE_X, WINSIZE_Y);
	if (!g->win || !g->frame.mlx_img)
		die("Cannot open window");
	g->frame.px = (unsigned int *)mlx_get_data_addr(g->frame.mlx_img,
			&bpp, &g->frame.line, &endian);
	capture_mouse(g, true);
}

static void	set_hooks( t_game *g )
{
	mlx_hook(g->win, 2, (1L << 0), key_down, g);
	mlx_hook(g->win, 3, (1L << 1), key_up, g);
	mlx_hook(g->win, 4, (1L << 2), click_hook, g);
	mlx_hook(g->win, 6, (1L << 6), mouse_hook, g);
	mlx_hook(g->win, 12, (1L << 15), expose_hook, g);
	mlx_hook(g->win, 17, (1L << 17), endgame, g);
	mlx_loop_hook(g->mlx, update, g);
}

/*
	Read a seed: digits only
*/
static bool	parse_seed( char *s, unsigned int *seed )
{
	*seed = 0;
	while (*s >= '0' && *s <= '9')
		*seed = *seed * 10 + *s++ - '0';
	return (!*s);
}

/*
	./cub3D				endless mode
	./cub3D 1234		endless mode, always the same levels
	./cub3D map.cub		play a map
*/
int	main( int ac, char **av )
{
	static t_game	g = {.fov = DEFAULT_FOV, .sens = DEFAULT_SENS,
		.lights = true, .show_map = true, .hp = MAX_HP};

	if (ac > 2)
		die("Usage: ./cub3D [map.cub | seed]");
	g.seed = time(NULL);
	if (ac == 2 && !parse_seed(av[1], &g.seed))
	{
		parse_mapfile(av[1], &g);
		start_level(&g);
	}
	else
		new_run(&g);
	init_mlx(&g);
	set_hooks(&g);
	mlx_loop(g.mlx);
	return (0);
}
