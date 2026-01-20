/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 13:56:01 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/15 10:12:41 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static void	actual_join(char *joined, char *str, char *new_str)
{
	int	i;
	int	sec_i;

	i = 0;
	sec_i = 0;
	while (str[i] != '\0')
	{
		joined[i] = str[i];
		i++;
	}
	while (new_str[sec_i] != '\0')
		joined[i++] = new_str[sec_i++];
	free(str);
	free(new_str);
	joined[i] = '\0';
}

static char	*join(char *str, char *new_str)
{
	char	*joined;
	int		i;

	if (!new_str)
		return (str);
	if (!str)
		return (NULL);
	if (str[0] == '\0')
		return (new_str);
	i = get_length(str) + get_length(new_str) + 1;
	joined = (char *)malloc(i * sizeof(char));
	if (!joined)
	{
		free(str);
		free(new_str);
		return (NULL);
	}
	actual_join(joined, str, new_str);
	return (joined);
}

static char	*read_next_line(int fd)
{
	char	*new_str;
	int		c;

	new_str = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!new_str)
		return (NULL);
	c = read(fd, new_str, BUFFER_SIZE);
	if (c <= 0)
	{
		free(new_str);
		return (NULL);
	}
	new_str[c] = '\0';
	return (new_str);
}

static char	*get_next_line_two(char *str, char *rest)
{
	if (find_nl(str) == 1)
	{
		str = get_result(str);
		if (!str)
		{
			if (rest)
				free(rest);
			return (NULL);
		}
	}
	return (str);
}

char	*get_next_line(int fd)
{
	char		*str;
	char		*buff;
	static char	*rest;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (rest)
		str = dup_rest(rest);
	else
		str = read_next_line(fd);
	if (!str)
		return (NULL);
	while (find_nl(str) == 0)
	{
		buff = read_next_line(fd);
		if (!buff)
			break ;
		str = join(str, buff);
		if (!str)
			return (NULL);
	}
	if (find_nl(str) == 1)
		rest = get_new_rest(str);
	str = get_next_line_two(str, rest);
	return (str);
}
