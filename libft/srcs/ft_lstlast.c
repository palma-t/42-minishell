/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstlast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 15:19:51 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/30 15:19:52 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstlast(t_list *lst)
{
	if (lst == NULL)
		return (NULL);
	if (lst->next == NULL)
		return (lst);
	else
		return (ft_lstlast(lst->next));
}

/* int	main(void)
{
	t_list l1;
	t_list l2;
	t_list l3;
	t_list l4;
	t_list l5;
	
	(&l1)->content = "gary";
	(&l2)->content = "sambrook";
	(&l3)->content = "eats";
	(&l4)->content = "big";
	(&l5)->content = "dinners";
	(&l1)->next = &l2;
	(&l2)->next = &l3;
	(&l3)->next = &l4;
	(&l4)->next = &l5;
	(&l5)->next = NULL;

	printf("%s\n", (char *)(ft_lstlast(&l1)->content));

	return (0);
} */
