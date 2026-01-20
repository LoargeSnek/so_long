/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 12:43:03 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/12 14:29:37 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	check_rect(char **map)
{
	int	x;
	int	l;
	int	y;

	x = 0;
	y = 0;
	while (map[y][x] != '\0')
		x++;
	l = x;
	while (map[y] != NULL)
	{
		x = 0;
		while (map[y][x] != '\0')
			x++;
		if (x != l)
			map_error(map, "ERROR: Map is not rectangular!\n");
		y++;
	}
}

static void	check_invalids(char **m)
{
	int	y;
	int	x;

	y = 0;
	while (m[y] != NULL)
	{
		x = 0;
		while (m[y][x] != '\0')
		{
			if (m[y][x] != '1' && m[y][x] != '0' && m[y][x] != 'P'
			&& m[y][x] != 'C' && m[y][x] != 'E' && m[y][x] != 'U'
			&& m[y][x] != 'D' && m[y][x] != 'R' && m[y][x] != 'L')
				map_error(m, "ERROR: Invalid Character detected!\n");
			x++;
		}
		y++;
	}
}

static void	check_border_2(char **map, int y, int x)
{
	while (x >= 0)
	{
		if (map[y][x] != '1')
			map_error(map, "ERROR: Map is not surrounded by Walls ('1')!\n");
		x--;
	}
	x = 0;
	while (y > 0)
	{
		if (map[y][x] != '1')
			map_error(map, "ERROR: Map is not surrounded by Walls ('1')!\n");
		y--;
	}
}

static void	check_border(char **map)
{
	int	x;
	int	y;

	x = 0;
	y = 0;
	while (map[y][x] != '\0')
	{
		if (map[y][x] != '1')
			map_error(map, "ERROR: Map is not surrounded by Walls ('1')!\n");
		x++;
	}
	x--;
	while (map[y] != NULL)
	{
		if (map[y][x] != '1')
			map_error(map, "ERROR: Map is not surrounded by Walls ('1')!\n");
		y++;
	}
	y--;
	check_border_2(map, y, x);
}

void	check_map(char **map)
{
	check_rect(map);
	check_invalids(map);
	check_border(map);
	check_params(map);
	check_solve(map);
}
