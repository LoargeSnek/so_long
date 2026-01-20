/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 12:22:03 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/18 13:39:19 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	check_goal(t_game_data *game, int y, int x)
{
	if (game->map[y][x] == 'C')
		game->c++;
	if (game->map[y][x] == 'E' && game->c == game->tc)
		end_game(game);
}

static void	do_move(t_game_data *game, int y, int x)
{
	check_goal(game, game->py + y, game->px + x);
	if (game->py == game->ey && game->px == game->ex)
	{
		game->map[game->py][game->px] = 'E';
		render_image(game, "./images/exit.xpm", game->py, game->px);
	}
	else
	{
		game->map[game->py][game->px] = '0';
		render_image(game, "./images/floor.xpm", game->py, game->px);
	}
	game->py += y;
	game->px += x;
	game->map[game->py][game->px] = 'P';
	if (y == -1)
		render_image(game, "./images/player_up.xpm", game->py, game->px);
	if (y == 1)
		render_image(game, "./images/player_down.xpm", game->py, game->px);
	if (x == -1)
		render_image(game, "./images/player_left.xpm", game->py, game->px);
	if (x == 1)
		render_image(game, "./images/player_right.xpm", game->py, game->px);
	game->moves++;
	write_score(game);
	do_enemy_moves(game);
}

static int	check_move(t_game_data *game, int y, int x)
{
	if (game->map[game->py + y][game->px + x] == '1')
		return (1);
	return (0);
}

int	check_key_code(int key, t_game_data *game)
{
	if (key == 119)
		if (check_move(game, -1, 0) == 0)
			do_move(game, -1, 0);
	if (key == 97)
		if (check_move(game, 0, -1) == 0)
			do_move(game, 0, -1);
	if (key == 115)
		if (check_move(game, 1, 0) == 0)
			do_move(game, 1, 0);
	if (key == 100)
		if (check_move(game, 0, 1) == 0)
			do_move(game, 0, 1);
	if (key == 65307)
		end_game(game);
	return (0);
}
