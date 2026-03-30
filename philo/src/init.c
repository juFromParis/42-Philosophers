/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:24:28 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/13 16:08:24 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

static void	init_philo(t_malloc **malloc_list, t_table *table, int nb_philo)
{
	int	i;

	table->philo = ft_malloc(malloc_list, T_PHILO, nb_philo);
	if (!table->philo)
		return ;
	i = 0;
	while (i < nb_philo)
	{
		table->philo[i].id = i;
		table->philo[i].status = THINKING;
		table->philo[i].table = table;
		pthread_mutex_init(&table->philo[i].mutex_philo, NULL);
		table->philo[i].last_eat = table->time_start;
		table->philo[i].nb_eat = 0;
		i++;
	}
}

void	init_table(t_malloc **malloc_list, t_table *table, char **av)
{
	int	i;

	table->malloc_list = malloc_list;
	table->nb_philo = ft_atoi(av[1]);
	table->time_die = ft_atoi(av[2]);
	table->time_eat = ft_atoi(av[3]);
	table->time_sleep = ft_atoi(av[4]);
	if (av[5])
		table->nb_eat = ft_atoi(av[5]);
	else
		table->nb_eat = 0;
	table->mutex_forks = ft_malloc(malloc_list, T_MUTEX, table->nb_philo);
	if (!table->mutex_forks)
		return ;
	table->status = 1;
	pthread_mutex_init(&table->mutex_status, NULL);
	table->time_start = get_time_ms();
	pthread_mutex_init(&table->mutex_print, NULL);
	i = 0;
	while (i < table->nb_philo)
	{
		pthread_mutex_init(&table->mutex_forks[i], NULL);
		i++;
	}
	init_philo(malloc_list, table, table->nb_philo);
}
