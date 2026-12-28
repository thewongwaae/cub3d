/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/06 17:11:42 by hwong             #+#    #+#             */
/*   Updated: 2023/05/17 18:23:26 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Find the widest line and the number of lines
	Only the end of the file may have empty lines
*/
static void	measure_map( char *s, t_game *g )
{
	int	width;

	while (*s && *s != '\n')
	{
		width = 0;
		while (s[width] && s[width] != '\n')
			width++;
		if (width > g->msize.x)
			g->msize.x = width;
		g->msize.y++;
		s += width + (s[width] == '\n');
	}
	while (*s == '\n')
		s++;
	if (*s)
		die("Newline in map");
}

/*
	Copy the map into a rectangle, padding short lines with
	spaces
*/
void	load_map( char *s, t_game *g )
{
	int	i;

	measure_map(s, g);
	g->raw = alloc(g->raw, g->msize.x * g->msize.y + 1);
	i = -1;
	while (++i < g->msize.x * g->msize.y)
	{
		g->raw[i] = ' ';
		if (*s && *s != '\n')
			g->raw[i] = *s++;
		if (*s == '\n' && (i + 1) % g->msize.x == 0)
			s++;
	}
}
