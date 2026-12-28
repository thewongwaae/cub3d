/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nnorazma <nnorazma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/24 14:21:52 by nnorazma          #+#    #+#             */
/*   Updated: 2023/05/24 14:43:54 by nnorazma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Start a sound in its own process, unless it's still playing
	Calling this every frame loops the sound
	If the player can't run (exit code != 0), stop trying
*/
void	play( t_game *g, int sound )
{
	static char	*paths[SOUNDS] = {"audio/space_walk.mp3",
		"audio/vine_boom.mp3", "audio/mgrr_alert.mp3",
		"audio/blaster.mp3", "audio/gem.mp3", "audio/hurt.mp3",
		"audio/splat.mp3", "audio/seele_ult.mp3"};
	static char	*volumes[SOUNDS] = {VOLUME_HALF, VOLUME_FULL, VOLUME_FULL,
		VOLUME_HALF, VOLUME_FULL, VOLUME_FULL, VOLUME_FULL, VOLUME_HALF};
	int			status;

	status = 0;
	if (g->sound[sound] < 0 || (g->sound[sound] > 0
			&& waitpid(g->sound[sound], &status, WNOHANG) == 0))
		return ;
	g->sound[sound] = -1;
	if (status != 0)
		return ;
	g->sound[sound] = fork();
	if (g->sound[sound] == 0)
	{
		execlp(SOUND_PLAYER, SOUND_PLAYER, VOLUME_FLAG,
			volumes[sound], paths[sound], NULL);
		_exit(1);
	}
}
