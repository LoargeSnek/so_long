/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 13:56:13 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/14 13:33:11 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	get_length(char	*s)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}

int	find_nl(char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '\n')
			return (1);
		if (str[i] == -1)
			return (2);
		i++;
	}
	return (0);
}

char	*dup_rest(char *rest)
{
	char	*str;
	int		i;

	i = get_length(rest) + 1;
	str = (char *)malloc(i * sizeof(char));
	if (!str)
	{
		free(rest);
		return (NULL);
	}
	i = 0;
	while (rest[i] != '\0')
	{
		str[i] = rest[i];
		i++;
	}
	str[i] = '\0';
	free(rest);
	return (str);
}

char	*get_new_rest(char *str)
{
	int		i;
	int		l;
	char	*new_rest;

	i = 0;
	while (str[i] != '\n' && str[i] != '\0')
		i++;
	if (str[i] == '\n')
		i++;
	l = 0;
	while (str[i + l] != '\0')
		l++;
	if (l == 0)
		return (NULL);
	new_rest = (char *)malloc((l + 1) * sizeof(char));
	if (!new_rest)
		return (NULL);
	l = 0;
	while (str[i] != '\0')
		new_rest[l++] = str[i++];
	new_rest[l] = '\0';
	return (new_rest);
}

char	*get_result(char *old_str)
{
	char	*new_str;
	int		i;

	i = 0;
	while (old_str[i] != '\n')
		i++;
	i += 2;
	new_str = (char *)malloc(i * sizeof(char));
	if (!new_str)
	{
		free(old_str);
		return (NULL);
	}
	i = 0;
	while (old_str[i] != '\n')
	{
		new_str[i] = old_str[i];
		i++;
	}
	new_str[i++] = '\n';
	new_str[i] = '\0';
	free(old_str);
	return (new_str);
}
