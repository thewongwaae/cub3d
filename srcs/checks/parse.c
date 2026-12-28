/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/06 17:12:14 by hwong             #+#    #+#             */
/*   Updated: 2023/05/24 15:40:06 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Read the whole file into one string
	First pass measures, second pass reads
*/
static char	*read_file( char *file )
{
	char	tmp[1024];
	char	*buf;
	int		fd;
	int		n;
	int		size;

	size = 0;
	fd = open(file, O_RDONLY);
	n = read(fd, tmp, sizeof(tmp));
	while (n > 0)
	{
		size += n;
		n = read(fd, tmp, sizeof(tmp));
	}
	close(fd);
	buf = malloc(size + 1);
	fd = open(file, O_RDONLY);
	if (n < 0 || !buf || fd < 0 || read(fd, buf, size) != size)
		die("Cannot read map file");
	close(fd);
	buf[size] = '\0';
	return (buf);
}

/*
	Convert "r, g, b" to 0xRRGGBB
*/
static int	parse_color( char *s )
{
	int	color;
	int	value;
	int	i;

	color = 0;
	i = -1;
	while (++i < 3)
	{
		while (*s == ' ')
			s++;
		if (*s < '0' || *s > '9')
			die("Bad color");
		value = 0;
		while (*s >= '0' && *s <= '9' && value < 256)
			value = value * 10 + *s++ - '0';
		while (*s == ' ')
			s++;
		if (value > 255 || *s != ",,"[i])
			die("Bad color");
		s += (*s == ',');
		color = color << 8 | value;
	}
	return (color);
}

/*
	Store one "ID value" line, return false if it isn't one
*/
static bool	parse_element( char *line, t_game *g )
{
	static char	*ids[6] = {"NO ", "SO ", "WE ", "EA ", "F ", "C "};
	static bool	found[6];
	int			i;

	i = 0;
	while (i < 6 && !starts_with(line, ids[i]))
		i++;
	if (i == 6)
		return (false);
	if (found[i])
		die("Duplicate texture or color");
	found[i] = true;
	line += ft_strlen(ids[i]);
	while (*line == ' ')
		line++;
	if (i < 4)
		g->paths[i] = line;
	else if (i == 4)
		g->floor = parse_color(line);
	else
		g->ceiling = parse_color(line);
	return (true);
}

/*
	Read the 6 elements in any order, skipping empty lines,
	what remains must be the map
*/
void	parse_mapfile( char *file, t_game *g )
{
	char	*s;
	char	*line;
	int		found;

	line = file + ft_strlen(file);
	if (line - file < 5 || !starts_with(line - 4, ".cub"))
		die("Invalid extension");
	s = read_file(file);
	found = 0;
	while (found < 6)
	{
		line = s;
		while (*s && *s != '\n')
			s++;
		if (!*s)
			die("Missing texture or color");
		*s++ = '\0';
		if (*line && !parse_element(line, g))
			die("Unknown line before map");
		found += (*line != '\0');
	}
	while (*s == '\n')
		s++;
	load_map(s, g);
}
