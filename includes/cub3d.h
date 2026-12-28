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
# include <time.h>
# include <sys/wait.h>
# include "mlx.h"

# define WINSIZE_X 1600
# define WINSIZE_Y 900
# define CELL_SIZE 30
# define MAP_W 400
# define MAP_H 270
# define MAX_PITCH 300
# define MAX_THINGS 256
# define MAX_LEVEL_SIZE 41

/* Movement is per second, not per frame: one step is 1/15 of a cell */
# define STEPS_PER_SEC 30
# define STEP_SIZE 0.0666667
# define FRAME_TIME 0.008
# define BOOM_TIME 0.3
# define MOUSE_SENS 0.003
# define SPRINT_SPEED 1.8
# define DOOR_SPEED 2.5
# define SHOT_TIME 0.3
# define MAX_HP 100
# define BITE 12
# define SIGHT 12
# define DEFAULT_SENS 0.1
# define DEFAULT_FOV 90

/* Sprite pixels of this color aren't drawn */
# define SEE_THROUGH 0XFF00FF
# define DARK_PURPLE 0X590696
# define PINK 0XC70A80
# define YELLOW 0XFBCB0A
# define GREEN 0X90EE90
# define BLUE 0XADD8E6
# define CYAN 0X3CE1EB
# define RED 0XE6283C
# define WHITE 0XFFFFFF
# define BLACK 0X101014

/* Map cells once parsed: ' ' is outside, the player's cell becomes FLOOR */
# define FLOOR '0'
# define WALL '1'
# define DOOR_SHUT '2'
# define DOOR_OPEN '3'

/* Things on the map, their cells become FLOOR too */
# define T_GEM 'G'
# define T_HEART 'H'
# define T_MONSTER 'M'
# define T_EXIT 'X'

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
#  define KEY_SHIFT 257
#  define KEY_C 8
#  define KEY_F 3
#  define KEY_L 37
#  define KEY_M 46
#  define KEY_P 35
#  define KEY_R 15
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
#  define KEY_SHIFT 0XFFE1
#  define KEY_C 'c'
#  define KEY_F 'f'
#  define KEY_L 'l'
#  define KEY_M 'm'
#  define KEY_P 'p'
#  define KEY_R 'r'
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
	GEM,
	HEART,
	MONSTER_1,
	MONSTER_2,
	PORTAL,
	BLASTER,
	BLASTER_FIRE,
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
	SPRINT,
	FIRE,
	KEYS
};

enum e_sound
{
	MUSIC,
	THUD,
	ALERT,
	SHOT,
	PICKUP,
	HURT,
	SPLAT,
	WARP,
	SOUNDS
};

enum e_state
{
	PLAYING,
	PAUSED,
	DEAD,
	WON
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
	double	hit;
	double	dist;
}	t_ray;

/* What to draw in one screen column, see get_column */
typedef struct s_column
{
	unsigned int	*px;
	long			pos;
	long			step;
	int				h;
	int				light;
	double			dist;
}	t_column;

/* Gem, heart, monster or exit. hp is used by monsters only */
typedef struct s_thing
{
	char	type;
	t_vecd	pos;
	double	depth;
	double	side;
	int		hp;
	bool	awake;
	double	hurt_end;
	double	next_bite;
}	t_thing;

/* A texture drawn flat on the screen */
typedef struct s_icon
{
	t_img	*tex;
	t_vec	pos;
	int		scale;
	int		light;
}	t_icon;

/* A filled rectangle */
typedef struct s_rect
{
	int	x;
	int	y;
	int	w;
	int	h;
}	t_rect;

typedef struct s_game
{
	void			*mlx;
	void			*win;
	char			*raw;
	char			*map;
	double			*slide;
	int				*path;
	int				*queue;
	bool			*seen;
	t_vec			msize;
	char			*paths[4];
	t_img			tex[TEXTURES];
	int				ceiling;
	int				floor;
	t_img			frame;
	t_column		cols[WINSIZE_X];
	t_vecd			pos;
	t_vecd			dir;
	int				fov;
	double			sens;
	bool			key[KEYS];
	bool			moved;
	double			last;
	double			boom_end;
	int				pitch;
	int				horizon;
	double			bob;
	bool			lights;
	bool			mouse_free;
	bool			show_map;
	int				state;
	int				level;
	unsigned int	seed;
	t_thing			things[MAX_THINGS];
	int				count;
	int				gems;
	int				gems_total;
	int				hp;
	int				kills;
	double			clock;
	double			hurt_end;
	double			next_shot;
	char			*message;
	double			message_end;
	pid_t			sound[SOUNDS];
}	t_game;

/* CHECKS AND PARSE */
void			parse_mapfile( char *file, t_game *g );
void			load_map( char *s, t_game *g );
void			start_level( t_game *g );

/* HOOKS */
int				key_down( int keycode, t_game *g );
int				key_up( int keycode, t_game *g );
int				mouse_hook( int x, int y, t_game *g );
int				click_hook( int button, int x, int y, t_game *g );
int				endgame( t_game *g );
void			rotate( t_game *g, double angle );
void			move( t_game *g, double steps );
void			warp_mouse( t_game *g, int x, int y );
void			capture_mouse( t_game *g, bool on );

/* GAME */
void			generate( t_game *g );
void			dig_maze( t_game *g );
int				rnd( t_game *g, int max );
void			new_run( t_game *g );
void			restart( t_game *g );
void			next_level( t_game *g );
void			find_paths( t_game *g );
void			move_monsters( t_game *g, double dt );
void			play_things( t_game *g, double dt );
void			hurt_player( t_game *g );
void			shoot( t_game *g );
void			say( t_game *g, char *message, double seconds );

/* INTERACTION */
void			play( t_game *g, int sound );
void			use_door( t_game *g );
void			slide_doors( t_game *g, double dt );

/* RENDER */
void			load_walls( t_game *g );
void			load_textures( t_game *g );
t_ray			cast( t_game *g, t_vecd dir, bool stop_at_doors );
void			raycast( t_game *g );
void			draw_columns( t_game *g );
unsigned int	shade( unsigned int color, int light );
int				light_at( t_game *g, double dist );
void			draw_things( t_game *g );
void			draw_minimap( t_game *g );
void			draw_hud( t_game *g );
void			draw_rect( t_game *g, t_rect r, int color );
void			draw_icon( t_game *g, t_icon icon );
void			draw_text( t_game *g, char *s, t_vec pos, int scale );
int				text_width( char *s, int scale );
int				update( t_game *g );
int				expose_hook( t_game *g );

/* UTILS */
void			die( char *msg );
int				ft_strlen( char *s );
bool			starts_with( char *s, char *prefix );
double			now( void );
char			*cell_at( t_game *g, int x, int y );
char			*add_text( char *dst, char *s );
char			*add_number( char *dst, int n );
void			*alloc( void *old, int size );

#endif
