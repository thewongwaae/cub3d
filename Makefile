NAME		= cub3D
CC			= gcc
RM			= rm -rf
CFLAGS		= -Wall -Werror -Wextra -O2 -std=gnu11

# Linux (and Windows through WSL2) downloads and builds its own mlx
ifeq ($(shell uname), Linux)
MLX_DIR		= mlx_linux
MLX_URL		= https://github.com/42Paris/minilibx-linux
MLX_COMMIT	= f07d00f07c5c652223f505b526f84dab73cf2598
MLXA		= $(MLX_DIR)/libmlx.a
MLX			= $(MLXA) -lXext -lX11 -lm
else
MLX_DIR		= mlx
MLXA		= libmlx.a
MLX			= -lmlx -framework OpenGL -framework AppKit $(MLXA)
endif
INCLUDES	= -I includes -I $(MLX_DIR)

CHECKS		= parse map level
HOOKS		= hooks move mouse
GAME		= generate maze levels path monsters things shoot
INTERACTION	= door audio
UTILS		= utils text platform
RENDER		= main render textures raycast columns sprites minimap hud font


SRCS 		= $(addsuffix .c, $(addprefix srcs/checks/, $(CHECKS))) \
			$(addsuffix .c, $(addprefix srcs/hooks/, $(HOOKS))) \
			$(addsuffix .c, $(addprefix srcs/game/, $(GAME))) \
			$(addsuffix .c, $(addprefix srcs/interaction/, $(INTERACTION))) \
			$(addsuffix .c, $(addprefix srcs/render/, $(RENDER))) \
			$(addsuffix .c, $(addprefix srcs/utils/, $(UTILS)))

# SRCS = test.c

OBJS_DIR	= objs/
OBJS		= $(addprefix $(OBJS_DIR), $(SRCS:c=o))

all: $(NAME)

ifeq ($(shell uname), Linux)
$(MLX_DIR)/mlx.h:
	@$(RM) $(MLX_DIR)
	git clone -q $(MLX_URL) $(MLX_DIR)
	git -C $(MLX_DIR) checkout -q $(MLX_COMMIT)

$(MLXA): | $(MLX_DIR)/mlx.h
	@$(MAKE) -s -C $(MLX_DIR) -f Makefile.mk INC=/usr/include \
		CC="$(CC) -std=gnu11 -w"
endif

$(OBJS): | $(MLXA)

$(OBJS_DIR)%.o: %.c includes/cub3d.h
	@mkdir -p $(dir $@)
	@printf "\033[0;33;1mGenerating cub3D objects... %-33.33s\r" $@
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(NAME): $(OBJS)
	@echo "\n\n\033[0;32;1mCompiling cub3D..."
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(MLX)
	@echo "\n\033[0mDone !"

clean:
	@echo "\033[38;5;160;1mRemoving objects..."
	@$(RM) $(OBJS_DIR)
	@echo "\033[0m"

fclean: clean
	@echo "\033[38;5;196;1mDeleting cub3D..."
	@$(RM) $(NAME)
	@echo "\033[0m"

re: fclean all

run: re
	@make clean