/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/09 12:46:25 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/13 15:43:57 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

static void	*rt_table(void *arg)
{
	t_table		*table;
	int			i;
	long		last;

	table = (t_table *)arg;
	while (get_status(table) == 1)
	{
		i = 0;
		while (i < table->nb_philo && get_status(table) == 1)
		{
			pthread_mutex_lock(&table->philo[i].mutex_philo);
			last = table->philo[i].last_eat;
			pthread_mutex_unlock(&table->philo[i].mutex_philo);
			if (get_time_ms() - last >= table->time_die)
			{
				set_status(table, 0);
				print_death(&table->philo[i]);
				break ;
			}
			i++;
		}
		usleep(50);
	}
	return (NULL);
}

static void	*rt_philo(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(1000 * (philo->table->time_eat));
	while (get_status(philo->table) == 1)
	{
		do_eat(philo);
		if (get_status(philo->table) == 0)
			break ;
		do_sleep(philo);
	}
	return (NULL);
}

static void	th_join_and_destroy(t_table *table, int created)
{
	int	i;

	pthread_join(table->thread, NULL);
	i = 0;
	while (i < created)
		pthread_join(table->philo[i++].thread, NULL);
	pthread_mutex_destroy(&table->mutex_print);
	pthread_mutex_destroy(&table->mutex_status);
	i = 0;
	while (i < table->nb_philo)
		pthread_mutex_destroy(&table->mutex_forks[i++]);
	i = 0;
	while (i < table->nb_philo)
		pthread_mutex_destroy(&table->philo[i++].mutex_philo);
}

void	threads_start(t_table *table)
{
	int	i;

	i = 0;
	if (pthread_create(&table->thread, NULL, rt_table, table) != 0)
		return ;
	while (i < table->nb_philo)
	{
		if (pthread_create(&table->philo[i].thread, NULL, rt_philo,
				&table->philo[i]) != 0)
		{
			set_status(table, 0);
			break ;
		}
		i++;
	}
	th_join_and_destroy(table, i);
}
