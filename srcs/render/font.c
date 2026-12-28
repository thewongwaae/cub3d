/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   font.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Each glyph is 3 x 5 dots, one bit per dot from the top left
	Anything but letters, digits and commas is a space
*/
static int	get_glyph( char c )
{
	static int	digits[] = {0X7B6F, 0X2C97, 0X73E7, 0X72CF, 0X5BC9,
		0X79CF, 0X79EF, 0X7292, 0X7BEF, 0X7BCF};
	static int	letters[] = {0X2BED, 0X6BAE, 0X3923, 0X6B6E, 0X79A7, 0X79A4,
		0X396B, 0X5BED, 0X7497, 0X126A, 0X5BAD, 0X4927,
		0X5FED, 0X6B6D, 0X2B6A, 0X6BA4, 0X2B51, 0X6BAD,
		0X388E, 0X7492, 0X5B6F, 0X5B6A, 0X5BFD, 0X5AAD,
		0X5A92, 0X72A7};

	if (c >= '0' && c <= '9')
		return (digits[c - '0']);
	if (c >= 'A' && c <= 'Z')
		return (letters[c - 'A']);
	if (c == ',')
		return (0X0014);
	return (0);
}

int	text_width( char *s, int scale )
{
	return ((ft_strlen(s) * 4 - 1) * scale);
}

/*
	Every dot has a shadow, to be readable on any wall
*/
void	draw_text( t_game *g, char *s, t_vec pos, int scale )
{
	t_rect	dot;
	int		shadow;
	int		i;

	shadow = 2;
	while (shadow--)
	{
		i = -1;
		while (++i < ft_strlen(s) * 15)
		{
			if (!(get_glyph(s[i / 15]) >> (14 - i % 15) & 1))
				continue ;
			dot.x = pos.x + (i / 15 * 4 + i % 3) * scale + shadow * scale / 2;
			dot.y = pos.y + i % 15 / 3 * scale + shadow * scale / 2;
			dot.w = scale;
			dot.h = scale;
			if (shadow)
				draw_rect(g, dot, BLACK);
			else
				draw_rect(g, dot, WHITE);
		}
	}
}
