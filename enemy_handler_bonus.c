/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_handler_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 12:24:08 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/18 13:30:57 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	add_enemy(t_enemy_data **lst, t_enemy_data *new)
{
	t_enemy_data	*temp;

	if (!*lst)
		*lst = new;
	else
	{
		temp = *lst;
		while (temp->next != NULL)
			temp = temp->next;
		temp->next = new;
	}
}

void	clear_enemies(t_enemy_data **lst)
{
	t_enemy_data	*temp;
	t_enemy_data	*temp2;

	temp = *lst;
	while (temp != NULL)
	{
		temp2 = temp;
		temp = temp->next;
		free(temp2);
	}
	*lst = NULL;
}

static void	create_enemy(t_enemy_data **lst, t_game_data *game, int y, int x)
{
	t_enemy_data	*temp;

	temp = (t_enemy_data *)malloc(sizeof(t_enemy_data));
	if (!temp)
	{
		clear_enemies(lst);
		map_error(game->map, "Malloc Error on Enemy Creation!\n");
	}
	temp->orientation = game->map[y][x];
	temp->y = y;
	temp->x = x;
	temp->next = NULL;
	add_enemy(lst, temp);
}

void	set_up_enemies(t_game_data *game)
{
	int				y;
	int				x;
	t_enemy_data	*lst;

	lst = NULL;
	y = 0;
	while (game->map[y] != NULL)
	{
		x = 0;
		while (game->map[y][x] != '\0')
		{
			if (game->map[y][x] == 'U' || game->map[y][x] == 'D'
			|| game->map[y][x] == 'L' || game->map[y][x] == 'R')
				create_enemy(&lst, game, y, x);
			x++;
		}
		y++;
	}
	game->enemies = lst;
}
