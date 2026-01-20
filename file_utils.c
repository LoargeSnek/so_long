/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 14:59:31 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/12 13:38:24 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	*read_full_line(int fd)
{
	char	*line;
	char	*new_line;

	line = get_next_line(fd);
	while (line)
	{
		new_line = get_next_line(fd);
		if (!new_line)
			break ;
		line = ft_strjoin(line, new_line);
		if (!line)
			print_exit("Error on ft_strjoin!\n");
	}
	return (line);
}

char	**read_map(char *fp)
{
	char	**map;
	int		fd;
	char	*line;

	fd = open(fp, O_RDONLY);
	if (fd <= 0)
		print_exit("Invalid fd!\n");
	line = read_full_line(fd);
	if (!line)
		print_exit("Error: Empty Map file!\n");
	map = ft_split(line, '\n');
	free(line);
	close(fd);
	if (!map)
		print_exit("Error on ft_split!\n");
	return (map);
}
