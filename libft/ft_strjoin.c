/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 17:33:12 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/01 13:29:43 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	part_2(char *r, char *s1, char *s2)
{
	size_t	l;
	size_t	i;

	l = 0;
	i = 0;
	while (s1[i] != '\0')
	{
		r[i] = s1[i];
		i++;
	}
	while (s2[l] != '\0')
		r[i++] = s2[l++];
	r[i] = '\0';
}

char	*ft_strjoin(char *s1, char *s2)
{
	char	*r;

	r = (char *)malloc((ft_strlen(s1) + ft_strlen(s2) + 1) * sizeof(char));
	if (!r)
	{
		free(s2);
		if (s1)
			free(s1);
		return (NULL);
	}
	part_2(r, s1, s2);
	free (s1);
	free(s2);
	return (r);
}
/*
#include <stdio.h>

int	main(void)
{
	char	*s1 = "Hello W";
	char	*s2 = "orld!";
	char	*r = ft_strjoin(s1, s2);
	printf("s1: %s\ns2: %s\nresult: %s\n", s1, s2, r);
	free(r);
}*/
