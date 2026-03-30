/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 09:22:55 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/09 11:46:36 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

int	main(int ac, char **av)
{
	t_malloc	*malloc_list;
	t_table		*table;

	malloc_list = NULL;
	if (ac == 5 || ac == 6)
	{
		if (is_valid_args(ac, av))
			return (1);
		table = ft_malloc(&malloc_list, T_TABLE, 1);
		if (!table)
			return (1);
		init_table(&malloc_list, table, av);
		threads_start(table);
		free_all(&malloc_list);
	}
	else
	{
		printf("Invalid number of arguments.\n");
		printf("Enter ./philo [number_of_philosophers]");
		printf(" [time_to_die] [time_to_eat] [time_to_sleep]\n");
	}
	return (0);
}
