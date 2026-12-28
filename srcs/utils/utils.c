/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nnorazma <nnorazma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/18 19:12:31 by hwong             #+#    #+#             */
/*   Updated: 2023/05/24 14:18:10 by nnorazma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	ft_strlen( char *s )
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

void	die( char *msg )
{
	if (write(2, "Error: ", 7) < 0 || write(2, msg, ft_strlen(msg)) < 0
		|| write(2, "\n", 1) < 0)
		exit(2);
	exit(1);
}

bool	starts_with( char *s, char *prefix )
{
	while (*prefix && *s == *prefix)
	{
		s++;
		prefix++;
	}
	return (!*prefix);
}

double	now( void )
{
	struct timeval	t;

	gettimeofday(&t, NULL);
	return (t.tv_sec + t.tv_usec / 1e6);
}

char	*cell_at( t_game *g, int x, int y )
{
	return (&g->map[y * g->msize.x + x]);
}
