/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_render.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 14:43:18 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/18 13:20:59 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	render_image(t_game_data *game, char *img_p, int y, int x)
{
	void	*img;
	int		h;
	int		w;

	img = mlx_xpm_file_to_image(game->game, img_p, &w, &h);
	mlx_put_image_to_window(game->game, game->win, img, x * 32, y * 32);
	mlx_destroy_image(game->game, img);
}

static void	find_image(t_game_data *game, int y, int x)
{
	if (game->map[y][x] == '0')
		render_image(game, "./images/floor.xpm", y, x);
	if (game->map[y][x] == '1')
		render_image(game, "./images/wall.xpm", y, x);
	if (game->map[y][x] == 'E')
		render_image(game, "./images/exit.xpm", y, x);
	if (game->map[y][x] == 'C')
		render_image(game, "./images/collectible.xpm", y, x);
	if (game->map[y][x] == 'P')
		render_image(game, "./images/player_down.xpm", y, x);
	if (game->map[y][x] == 'L')
		render_image(game, "./images/monster_left.xpm", y, x);
	if (game->map[y][x] == 'R')
		render_image(game, "./images/monster_right.xpm", y, x);
	if (game->map[y][x] == 'U')
		render_image(game, "./images/monster_up.xpm", y, x);
	if (game->map[y][x] == 'D')
		render_image(game, "./images/monster_down.xpm", y, x);
}

static void	render_map(t_game_data *game)
{
	int	x;
	int	y;

	y = 0;
	while (game->map[y] != NULL)
	{
		x = 0;
		while (game->map[y][x] != '\0')
		{
			find_image(game, y, x);
			x++;
		}
		y++;
	}
}

static int	get_height(char **map)
{
	int	i;

	i = 0;
	while (map[i] != NULL)
		i++;
	return (i);
}

void	set_up_map(t_game_data *game)
{
	int	w;
	int	h;

	w = ft_strlen(game->map[0]);
	h = get_height(game->map);
	game->win = mlx_new_window(game->game, w * 32, h * 32, "Slime Escape");
	render_map(game);
}
