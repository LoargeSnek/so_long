/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map_params.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 12:49:19 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/12 13:18:14 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	count_p(char **map)
{
	int	p;
	int	y;
	int	x;

	p = 0;
	y = 1;
	while (map[y] != NULL)
	{
		x = 1;
		while (map[y][x] != '\0')
		{
			if (map[y][x] == 'P')
				p++;
			x++;
		}
		y++;
	}
	if (p != 1)
		map_error(map, "ERROR: Wrong Amount of 'P' (expected: 1)!\n");
}

static void	count_e(char **map)
{
	int	e;
	int	y;
	int	x;

	e = 0;
	y = 1;
	while (map[y] != NULL)
	{
		x = 1;
		while (map[y][x] != '\0')
		{
			if (map[y][x] == 'E')
				e++;
			x++;
		}
		y++;
	}
	if (e != 1)
		map_error(map, "ERROR: Wrong Amount of 'E' (expected: 1)!\n");
}

int	count_c(char **map)
{
	int	c;
	int	y;
	int	x;

	c = 0;
	y = 1;
	while (map[y] != NULL)
	{
		x = 1;
		while (map[y][x] != '\0')
		{
			if (map[y][x] == 'C')
				c++;
			x++;
		}
		y++;
	}
	if (c == 0)
		map_error(map, "ERROR: Not enough 'C' (need at least 1)!\n");
	return (c);
}

void	check_params(char **map)
{
	count_p(map);
	count_e(map);
	count_c(map);
}
