/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   status.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 13:28:52 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/09 12:08:27 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

int	is_everyone_eat(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->nb_philo)
	{
		pthread_mutex_lock(&table->philo[i].mutex_philo);
		if (table->philo[i].nb_eat < table->nb_eat)
		{
			pthread_mutex_unlock(&table->philo[i].mutex_philo);
			return (0);
		}
		pthread_mutex_unlock(&table->philo[i].mutex_philo);
		i++;
	}
	return (1);
}

int	get_status(t_table *table)
{
	int	value;

	pthread_mutex_lock(&table->mutex_status);
	value = table->status;
	pthread_mutex_unlock(&table->mutex_status);
	return (value);
}

void	set_status(t_table *table, int value)
{
	pthread_mutex_lock(&table->mutex_status);
	table->status = value;
	pthread_mutex_unlock(&table->mutex_status);
}
