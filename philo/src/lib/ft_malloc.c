/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_malloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 11:44:50 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/20 10:51:33 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/philo.h"

static void	*ft_malloc_init(t_type type, size_t nb)
{
	void	*ptr;

	ptr = NULL;
	if (type == T_CHAR)
		ptr = malloc(sizeof(char) * nb);
	else if (type == T_CHAR_TAB)
		ptr = malloc(sizeof(char *) * nb);
	else if (type == T_INT)
		ptr = malloc(sizeof(int) * nb);
	else if (type == T_INT_TAB)
		ptr = malloc(sizeof(int *) * nb);
	else if (type == T_TABLE)
		ptr = malloc(sizeof(t_table) * nb);
	else if (type == T_PHILO)
		ptr = malloc(sizeof(t_philo) * nb);
	else if (type == T_MUTEX)
		ptr = malloc(sizeof(pthread_mutex_t) * nb);
	return (ptr);
}

void	*ft_malloc(t_malloc **list, t_type type, size_t nb)
{
	t_malloc	*new_node;
	void		*ptr;

	ptr = ft_malloc_init(type, nb);
	if (!ptr)
		return (NULL);
	new_node = malloc(sizeof(t_malloc));
	if (!new_node)
		return (free(ptr), NULL);
	new_node->address = ptr;
	new_node->type = type;
	new_node->next = *list;
	new_node->size = nb;
	*list = new_node;
	return (ptr);
}

void	print_all_malloc(t_malloc *list)
{
	printf("\n");
	printf("-- MALLOCS ----------------------------------------------\n");
	while (list)
	{
		printf("address: %p | size: %zu\n",
			list->address,
			list->size);
		list = list->next;
	}
	printf("---------------------------------------------------------\n");
}

void	free_all(t_malloc **list)
{
	t_malloc	*tmp;

	while (*list)
	{
		tmp = *list;
		*list = (*list)->next;
		free(tmp->address);
		free(tmp);
	}
}
