/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_movement_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 13:40:17 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/19 13:56:31 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	do_move_h(t_game_data *game, t_enemy_data *e, int x)
{
	if (game->map[e->y][e->x + x] != '0' && game->map[e->y][e->x + x] != 'P')
	{
		if (e->orientation == 'L')
			e->orientation = 'R';
		else
			e->orientation = 'L';
		x *= -1;
	}
	if (game->map[e->y][e->x] != 'P')
	{
		game->map[e->y][e->x] = '0';
		render_image(game, "./images/floor.xpm", e->y, e->x);
	}
	if (game->map[e->y][e->x + x] == 'P')
		game_over(game, e->orientation);
	e->x += x;
	game->map[e->y][e->x] = e->orientation;
	if (e->orientation == 'L')
		render_image(game, "./images/monster_left.xpm", e->y, e->x);
	else
		render_image(game, "./images/monster_right.xpm", e->y, e->x);
}

static void	do_move_v(t_game_data *game, t_enemy_data *e, int y)
{
	if (game->map[e->y + y][e->x] != '0' && game->map[e->y + y][e->x] != 'P')
	{
		if (e->orientation == 'U')
			e->orientation = 'D';
		else
			e->orientation = 'U';
		y *= -1;
	}
	if (game->map[e->y][e->x] != 'P')
	{
		game->map[e->y][e->x] = '0';
		render_image(game, "./images/floor.xpm", e->y, e->x);
	}
	if (game->map[e->y + y][e->x] == 'P')
		game_over(game, e->orientation);
	e->y += y;
	game->map[e->y][e->x] = e->orientation;
	if (e->orientation == 'D')
		render_image(game, "./images/monster_down.xpm", e->y, e->x);
	else
		render_image(game, "./images/monster_up.xpm", e->y, e->x);
}

static int	check_surroundings(t_game_data *g, t_enemy_data *e)
{
	if (g->map[e->y][e->x] == 'P')
		game_over(g, e->orientation);
	if (e->orientation == 'D' || e->orientation == 'U')
	{
		if ((g->map[e->y + 1][e->x] != '0' && g->map[e->y + 1][e->x] != 'P')
		&& (g->map[e->y - 1][e->x] != '0' && g->map[e->y - 1][e->x] != 'P'))
			return (1);
	}
	if (e->orientation == 'L' || e->orientation == 'R')
	{
		if ((g->map[e->y][e->x + 1] != '0' && g->map[e->y][e->x + 1] != 'P')
		&& (g->map[e->y][e->x - 1] != '0' && g->map[e->y][e->x - 1] != 'P'))
			return (1);
	}
	return (0);
}

void	do_enemy_moves(t_game_data *game)
{
	t_enemy_data	*e;

	e = game->enemies;
	while (e != NULL)
	{
		if (e->orientation == 'D')
		{
			if (check_surroundings(game, e) == 0)
				do_move_v(game, e, 1);
		}
		else if (e->orientation == 'U')
			if (check_surroundings(game, e) == 0)
				do_move_v(game, e, -1);
		if (e->orientation == 'L')
		{
			if (check_surroundings(game, e) == 0)
				do_move_h(game, e, -1);
		}
		else if (e->orientation == 'R')
			if (check_surroundings(game, e) == 0)
				do_move_h(game, e, 1);
		e = e->next;
	}
}
