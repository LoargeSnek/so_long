/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 11:22:43 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/06 11:22:46 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *))
{
	t_list	*newtemp;
	t_list	*newlst;

	newlst = ft_lstnew(f(lst->content));
	if (!newlst)
		return (NULL);
	lst = lst->next;
	newtemp = newlst;
	while (lst)
	{
		newtemp->next = ft_lstnew(f(lst->content));
		if (!newtemp->next)
		{
			ft_lstclear(&newlst);
			return (NULL);
		}
		lst = lst->next;
		newtemp = newtemp->next;
	}
	return (newlst);
}
/*
#include <stdio.h>

void	delete(void *content)
{
	free(content);
}

void	*new(void *content)
{
	char	*s = (char *)malloc(3);
	s[0] = *(char *)content;
	s[0] -= 32;
	s[1] = *(char *)(content + 1);
	s[2] = '\0';
	return (s);
}

int	main(void)
{
	char	*s1 = ft_strdup("aa");
	char	*s2 = ft_strdup("gg");
	char	*s3 = ft_strdup("yy");
	t_list	*start = ft_lstnew((void *)s1);
	ft_lstadd_back(&start, ft_lstnew((void *)s2));
	ft_lstadd_back(&start, ft_lstnew((void *)s3));
	t_list	*t1 = start;
	t_list	*newlst = ft_lstmap(start, &new, &delete);
	printf("Base:\n");
	t_list	*t2 = newlst;
	while (start)
	{
		printf("%s\n", (char *)start->content);
		start = start->next;
	}
	while (newlst)
	{
		printf("%s\n", (char *)newlst->content);
		newlst = newlst->next;
	}
	ft_lstclear(&t1, &delete);
	ft_lstclear(&t2, &delete);
}*/
