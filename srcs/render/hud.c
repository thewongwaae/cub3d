/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_icon( t_game *g, t_icon icon )
{
	unsigned int	px;
	int				x;
	int				y;

	y = -1;
	while (++y < icon.tex->h * icon.scale && icon.pos.y + y < WINSIZE_Y)
	{
		x = -1;
		while (++x < icon.tex->w * icon.scale)
		{
			px = icon.tex->px[x / icon.scale * icon.tex->h + y / icon.scale];
			if (px != SEE_THROUGH)
				g->frame.px[(icon.pos.y + y) * (g->frame.line / 4)
					+ icon.pos.x + x] = shade(px, icon.light);
		}
	}
}

/*
	The blaster swings with every step and kicks with every shot
*/
static void	draw_blaster( t_game *g )
{
	t_icon	gun;
	double	kick;

	kick = fmax(g->next_shot - g->clock, 0) / SHOT_TIME;
	gun.scale = 8;
	gun.light = 256;
	gun.tex = &g->tex[BLASTER + (kick > 0.7)];
	gun.pos.x = WINSIZE_X / 2 - gun.tex->w * 4 + 18 * sin(g->bob / 2);
	gun.pos.y = WINSIZE_Y - gun.tex->h * 8 + 24
		+ 8 * fabs(cos(g->bob / 2)) + 50 * kick;
	draw_icon(g, gun);
}

/*
	Health, gems, level and time
*/
static void	draw_status( t_game *g )
{
	char	text[64];
	char	*end;
	int		i;

	draw_icon(g, (t_icon){&g->tex[HEART], {20, WINSIZE_Y - 62}, 3, 256});
	draw_rect(g, (t_rect){76, WINSIZE_Y - 54, 308, 32}, BLACK);
	draw_rect(g, (t_rect){80, WINSIZE_Y - 50, g->hp * 3, 24}, RED);
	i = -1;
	while (++i < g->gems_total && i < 14)
		draw_icon(g, (t_icon){&g->tex[GEM], {WINSIZE_X - 60 - i * 40,
			WINSIZE_Y - 62}, 3, 60 + 196 * (i < g->gems)});
	end = text;
	if (g->level)
		end = add_text(add_number(add_text(end, "LEVEL "), g->level), "   ");
	end = add_text(add_number(add_text(end, "KILLS "), g->kills), "   ");
	add_number(add_text(end, "TIME "), g->clock);
	draw_text(g, text, (t_vec){WINSIZE_X - 20 - text_width(text, 5), 20}, 5);
}

static void	draw_messages( t_game *g )
{
	static char	*titles[] = {"", "PAUSED", "YOU DIED", "YOU ESCAPED"};
	static char	*hints[] = {"", "PRESS P TO GO ON", "PRESS R TO TRY AGAIN",
		"PRESS R TO PLAY AGAIN"};
	char		*s;

	s = titles[g->state];
	if (g->state != PLAYING)
	{
		draw_text(g, s, (t_vec){(WINSIZE_X - text_width(s, 20)) / 2, 280}, 20);
		s = hints[g->state];
		draw_text(g, s, (t_vec){(WINSIZE_X - text_width(s, 7)) / 2, 420}, 7);
	}
	else if (g->message && now() < g->message_end)
	{
		s = g->message;
		draw_text(g, s, (t_vec){(WINSIZE_X - text_width(s, 7)) / 2, 180}, 7);
	}
}

/*
	Plain maps only show pause messages, the rest needs things
*/
void	draw_hud( t_game *g )
{
	int	i;

	if (g->count || g->state >= DEAD)
	{
		i = -1;
		while (g->state != PAUSED && (g->clock < g->hurt_end
				|| g->state == DEAD) && ++i < g->frame.line / 4 * WINSIZE_Y)
			g->frame.px[i] = (g->frame.px[i] >> 1 & 0X7F7F7F) + 0X600000;
		if (g->state == PLAYING)
		{
			draw_blaster(g);
			draw_rect(g, (t_rect){WINSIZE_X / 2 - 2, WINSIZE_Y / 2 - 2, 4, 4},
				WHITE);
		}
		draw_status(g);
	}
	draw_messages(g);
}
