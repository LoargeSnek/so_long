/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 11:21:30 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/06 11:21:34 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*temp;

	if (!*lst)
		*lst = new;
	else
	{
		temp = ft_lstlast(*lst);
		temp->next = new;
	}
}
/*
#include <stdio.h>

int	main(void)
{
	char	*s1 = "Hello ";
	char	*s2 = "World";
	char	*s3 = "!";
	
	t_list	*start = ft_lstnew((void *)s1);
	t_list	**lst = &start;
	ft_lstadd_back(lst, ft_lstnew((void *)s2));
	ft_lstadd_back(lst, ft_lstnew((void *)s3));
	while (start)
	{
		printf("%s\n", (char *)start->content);
		start = start->next;
	}
}*/
