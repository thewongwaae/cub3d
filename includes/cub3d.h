/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hwong <hwong@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/11 16:37:23 by hwong             #+#    #+#             */
/*   Updated: 2023/05/24 16:17:09 by hwong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <unistd.h>
# include <stdlib.h>
# include <math.h>
# include <stdbool.h>
# include <signal.h>
# include <sys/time.h>
# include <sys/wait.h>
# include "mlx.h"

# define WINSIZE_X 1600
# define WINSIZE_Y 900
# define CELL_SIZE 30
# define PLAYER_SIZE 4

/* Movement is per second, not per frame: one step is 1/15 of a cell */
# define STEPS_PER_SEC 30
# define STEP_SIZE 0.0666667
# define FRAME_TIME 0.008
# define BOOM_TIME 0.3
# define MOUSE_SENS 0.005
# define DEFAULT_SENS 0.1
# define DEFAULT_FOV 90

# define DARK_PURPLE 0X590696
# define PINK 0XC70A80
# define YELLOW 0XFBCB0A
# define GREEN 0X90EE90
# define BLUE 0XADD8E6

/* Map cells once parsed: ' ' is outside, the player's cell becomes FLOOR */
# define FLOOR '0'
# define WALL '1'
# define DOOR_SHUT '2'
# define DOOR_OPEN '3'

/* Key codes and sound player: macOS uses its own, Linux uses X11's */
# ifdef __APPLE__
#  define KEY_W 13
#  define KEY_A 0
#  define KEY_S 1
#  define KEY_D 2
#  define KEY_UP 126
#  define KEY_DOWN 125
#  define KEY_LEFT 123
#  define KEY_RIGHT 124
#  define KEY_SPACE 49
#  define KEY_ESC 53
#  define KEY_FOV_DOWN 33
#  define KEY_FOV_UP 30
#  define KEY_FOV_RESET 42
#  define KEY_SENS_DOWN 27
#  define KEY_SENS_UP 24
#  define KEY_SENS_RESET 51
#  define SOUND_PLAYER "afplay"
#  define VOLUME_FLAG "-v"
#  define VOLUME_HALF "0.5"
#  define VOLUME_FULL "1"
# else
#  define KEY_W 'w'
#  define KEY_A 'a'
#  define KEY_S 's'
#  define KEY_D 'd'
#  define KEY_UP 0XFF52
#  define KEY_DOWN 0XFF54
#  define KEY_LEFT 0XFF51
#  define KEY_RIGHT 0XFF53
#  define KEY_SPACE ' '
#  define KEY_ESC 0XFF1B
#  define KEY_FOV_DOWN '['
#  define KEY_FOV_UP ']'
#  define KEY_FOV_RESET 0X5C
#  define KEY_SENS_DOWN '-'
#  define KEY_SENS_UP '='
#  define KEY_SENS_RESET 0XFF08
#  define SOUND_PLAYER "mpg123"
#  define VOLUME_FLAG "-qf"
#  define VOLUME_HALF "16384"
#  define VOLUME_FULL "32768"
# endif

enum e_texture
{
	NORTH,
	SOUTH,
	WEST,
	EAST,
	DOOR,
	ROCK,
	TEXTURES
};

enum e_key
{
	FORWARD,
	BACKWARD,
	STRAFE_L,
	STRAFE_R,
	TURN_L,
	TURN_R,
	KEYS
};

enum e_sound
{
	MUSIC,
	THUD,
	COLLIDE,
	SOUNDS
};

typedef struct s_vec
{
	int	x;
	int	y;
}	t_vec;

typedef struct s_vecd
{
	double	x;
	double	y;
}	t_vecd;

/* Wall textures are stored column by column, the way they are drawn */
typedef struct s_img
{
	void			*mlx_img;
	unsigned int	*px;
	int				line;
	int				w;
	int				h;
}	t_img;

typedef struct s_ray
{
	t_vecd	dir;
	t_vecd	delta;
	t_vecd	side;
	t_vec	step;
	t_vec	map;
	bool	hit_y;
	char	cell;
	double	dist;
}	t_ray;

/* What to draw in one screen column, see get_column */
typedef struct s_column
{
	unsigned int	*px;
	long			pos;
	long			step;
	int				h;
}	t_column;

typedef struct s_game
{
	void	*mlx;
	void	*win;
	char	*map;
	t_vec	msize;
	char	*paths[TEXTURES];
	t_img	tex[TEXTURES];
	int		ceiling;
	int		floor;
	t_img	frame;
	t_vecd	pos;
	t_vecd	dir;
	int		fov;
	double	sens;
	bool	key[KEYS];
	bool	moved;
	double	last;
	double	boom_end;
	pid_t	sound[SOUNDS];
}	t_game;

/* CHECKS AND PARSE */
void	parse_mapfile( char *file, t_game *g );
void	load_map( char *s, t_game *g );

/* HOOKS */
int		key_down( int keycode, t_game *g );
int		key_up( int keycode, t_game *g );
int		mouse_hook( int x, int y, t_game *g );
int		expose_hook( t_game *g );
int		endgame( t_game *g );
void	rotate( t_game *g, double angle );
void	move( t_game *g, double steps );

/* INTERACTION */
void	play( t_game *g, int sound );
void	use_door( t_game *g );

/* RENDER */
void	load_textures( t_game *g );
t_ray	cast( t_game *g, t_vecd dir, char passable );
void	raycast( t_game *g );
int		update( t_game *g );

/* UTILS */
void	die( char *msg );
int		ft_strlen( char *s );
bool	starts_with( char *s, char *prefix );
double	now( void );
char	*cell_at( t_game *g, int x, int y );

#endif
