/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nnorazma <nnorazma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/19 17:12:52 by nnorazma          #+#    #+#             */
/*   Updated: 2023/05/24 15:40:21 by nnorazma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Load an xpm and rotate it into columns, so that drawing a
	wall reads memory in order
*/
static void	load_texture( t_game *g, t_img *img, char *path )
{
	unsigned int	*src;
	int				bpp;
	int				endian;
	int				i;

	img->mlx_img = mlx_xpm_file_to_image(g->mlx, path, &img->w, &img->h);
	if (!img->mlx_img)
		die(path);
	src = (unsigned int *)mlx_get_data_addr(img->mlx_img, &bpp,
			&img->line, &endian);
	img->px = alloc(img->px, sizeof(int) * img->w * img->h);
	i = -1;
	while (++i < img->w * img->h)
		img->px[i] = src[i % img->h * (img->line / 4) + i / img->h];
}

void	load_walls( t_game *g )
{
	int	i;

	i = -1;
	while (++i < DOOR)
	{
		if (g->tex[i].mlx_img)
			mlx_destroy_image(g->mlx, g->tex[i].mlx_img);
		load_texture(g, &g->tex[i], g->paths[i]);
	}
}

/*
	Textures that are the same on every map
*/
void	load_textures( t_game *g )
{
	static char	*paths[] = {"textures/amogus.xpm", "textures/rock.xpm",
		"textures/gem.xpm", "textures/heart.xpm",
		"textures/monster_1.xpm", "textures/monster_2.xpm",
		"textures/portal.xpm", "textures/blaster.xpm",
		"textures/blaster_fire.xpm"};
	int			i;

	i = DOOR - 1;
	while (++i < TEXTURES)
		load_texture(g, &g->tex[i], paths[i - DOOR]);
}
