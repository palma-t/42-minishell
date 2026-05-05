/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 16:15:55 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/30 16:15:55 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void*))
{
	t_list	*new;

	if (lst == NULL)
		return (NULL);
	new = ft_lstnew(f(lst->content));
	if (new == NULL)
	{
		ft_lstclear(&new, del);
		return (NULL);
	}
	if (lst->next)
		new->next = ft_lstmap(lst->next, f, del);
	return (new);
}

/* t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void*))
{
	if (lst == NULL)
		return (NULL);
	t_list *(new) = (t_list *)malloc(sizeof(t_list));
	if (new == NULL)
		return (NULL);
	if (lst->next)
	{
		new->next = ft_lstmap(lst->next, f, del);
		if (new->next == NULL)
		{
			free(new);
			return (NULL);
		}
	}
	new->content = f(lst->content);
	return (new);
} */

/* 
int	main(void)
{
	t_list test;
	t_list *p = &test;

	p->next = NULL;
	p->content = (void *)90;

	ft_lstmap(p, (void*)ft_strlen, free);
	return (0);
} */