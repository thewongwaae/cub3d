/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   text.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by hwong             #+#    #+#             */
/*   Updated: 2026/12/28 12:00:00 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	Append to a string, return its new end
*/
char	*add_text( char *dst, char *s )
{
	while (*s)
		*dst++ = *s++;
	*dst = '\0';
	return (dst);
}

char	*add_number( char *dst, int n )
{
	if (n > 9)
		dst = add_number(dst, n / 10);
	*dst++ = '0' + n % 10;
	*dst = '\0';
	return (dst);
}

/*
	Replace an allocation with a new one, filled with zeros
*/
void	*alloc( void *old, int size )
{
	char	*new;

	free(old);
	new = malloc(size);
	if (!new)
		die("Out of memory");
	while (size--)
		new[size] = 0;
	return (new);
}
