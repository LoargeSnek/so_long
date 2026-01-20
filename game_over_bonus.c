/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_over_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 12:35:25 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/19 13:52:12 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	game_over(t_game_data *game, char o)
{
	if (o == 'L' || o == 'R')
	{
		render_image(game, "./images/gameover_h_1.xpm", game->py, game->px);
		sleep(1);
		render_image(game, "./images/gameover_h_2.xpm", game->py, game->px);
		sleep(1);
		render_image(game, "./images/gameover_h_2.xpm", game->py, game->px);
		sleep(1);
	}
	else
	{
		render_image(game, "./images/gameover_v_1.xpm", game->py, game->px);
		sleep(1);
		render_image(game, "./images/gameover_v_2.xpm", game->py, game->px);
		sleep(1);
		render_image(game, "./images/gameover_v_2.xpm", game->py, game->px);
		sleep(1);
	}
	end_game(game);
}
