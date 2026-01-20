/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map_solve.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 13:14:37 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/12 14:47:17 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	override_surroundings(char **t, int y, int x, int *c)
{
	if (t[y][x + 1] != '1' && t[y][x + 1] != 'P' && t[y][x + 1] != 'c')
	{
		t[y][x + 1] = 'c';
		*c = 1;
	}
	if (t[y][x - 1] != '1' && t[y][x - 1] != 'P' && t[y][x - 1] != 'c')
	{
		t[y][x - 1] = 'c';
		*c = 1;
	}
	if (t[y + 1][x] != '1' && t[y + 1][x] != 'P' && t[y + 1][x] != 'c')
	{
		t[y + 1][x] = 'c';
		*c = 1;
	}
	if (t[y - 1][x] != '1' && t[y - 1][x] != 'P' && t[y - 1][x] != 'c')
	{
		t[y - 1][x] = 'c';
		*c = 1;
	}
}

static void	first_run(char **t)
{
	int	x;
	int	y;
	int	c;

	y = 1;
	c = 0;
	while (t[y] != NULL)
	{
		x = 1;
		while (t[y][x] != '\0')
		{
			if (t[y][x] == 'P')
				override_surroundings(t, y, x, &c);
			x++;
		}
		y++;
	}
}

static void	fill_temp(char **t)
{
	int	c;
	int	x;
	int	y;

	c = 1;
	while (c > 0)
	{
		c = 0;
		y = 1;
		while (t[y] != NULL)
		{
			x = 1;
			while (t[y][x] != '\0')
			{
				if (t[y][x] == 'c')
					override_surroundings(t, y, x, &c);
				x++;
			}
			y++;
		}
	}
}

static int	check_remains(char **t)
{
	int	x;
	int	y;

	y = 1;
	while (t[y] != NULL)
	{
		x = 1;
		while (t[y][x] != '\0')
		{
			if (t[y][x] == 'C' || t[y][x] == 'E')
				return (1);
			x++;
		}
		y++;
	}
	return (0);
}

/*static void	print_map(char **m)
{
	int y = 0;

	while (m[y] != NULL)
	{
		ft_printf("%s\n", m[y]);
		y++;
	}
}*/

void	check_solve(char **map)
{
	char	**temp;

	temp = map_dupe(map);
	if (!temp)
		map_error(map, "Error on map_dupe!\n");
	first_run(temp);
	fill_temp(temp);
	if (check_remains(temp) == 1)
	{
		free_map(temp);
		map_error(map, "ERROR: No solveable Path!\n");
	}
	free_map(temp);
}
