/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 15:19:28 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/04/30 15:19:29 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	new->next = *lst;
	*lst = new;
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
	(&l4)->next = NULL;
	(&l5)->next = NULL;

	t_list *p1 = (&l1);
	t_list **pp1 = &p1;
	t_list *p5 = &l5;

	ft_lstadd_front(&p1, p5);

	printf("%s\n", (char *)p1->content);

	return (0);
} */