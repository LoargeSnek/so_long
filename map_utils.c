/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 14:00:47 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/12 14:18:09 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	free_map(char **temp)
{
	int	i;

	i = 0;
	while (temp[i] != NULL)
	{
		free(temp[i]);
		i++;
	}
	free(temp);
}

static int	count_lines(char **map)
{
	int	i;

	i = 0;
	while (map[i] != NULL)
		i++;
	i++;
	return (i);
}

static void	free_dupe(char **dupe, int y)
{
	y--;
	while (y >= 0)
	{
		free(dupe[y]);
		y--;
	}
	free(dupe);
}

char	**map_dupe(char **map)
{
	char	**dupe;
	int		y;

	dupe = (char **)malloc(sizeof(char *) * count_lines(map));
	if (!dupe)
		return (NULL);
	y = 0;
	while (map[y] != NULL)
	{
		dupe[y] = ft_strdup(map[y]);
		if (!dupe[y])
		{
			free_dupe(dupe, y);
			return (NULL);
		}
		y++;
	}
	dupe[y] = NULL;
	return (dupe);
}
