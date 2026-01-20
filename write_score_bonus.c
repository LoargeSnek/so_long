/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write_score_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 14:03:37 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/19 14:37:51 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	score_error(t_game_data *game)
{
	int	i;

	i = 0;
	while (game->map[i] != NULL)
	{
		free(game->map[i]);
		i++;
	}
	free(game->map);
	mlx_destroy_window(game->game, game->win);
	mlx_destroy_display(game->game);
	free(game->game);
	clear_enemies(&(game->enemies));
	print_exit("malloc Error in write_score!\n");
}

void	write_score(t_game_data *game)
{
	char	*s;

	s = ft_itoa(game->moves);
	if (!s)
		score_error(game);
	ft_printf("Moves: %i\n", game->moves);
	render_image(game, "./images/wall.xpm", 0, 2);
	render_image(game, "./images/wall.xpm", 0, 3);
	render_image(game, "./images/wall.xpm", 0, 4);
	mlx_string_put(game->game, game->win, 70, 15, 0xffffff, s);
	free(s);
}
