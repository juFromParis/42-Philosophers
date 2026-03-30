/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 13:29:30 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/09 11:25:14 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

void	print_action(t_philo *philo, char *msg)
{
	pthread_mutex_lock(&philo->table->mutex_print);
	if (get_status(philo->table) == 1)
		printf("%ld %d %s\n", time_from_start(philo->table), philo->id + 1, msg);
	pthread_mutex_unlock(&philo->table->mutex_print);
}

void	print_death(t_philo *philo)
{
	pthread_mutex_lock(&philo->table->mutex_print);
	printf("%ld %d died\n", time_from_start(philo->table), philo->id + 1);
	pthread_mutex_unlock(&philo->table->mutex_print);
}
