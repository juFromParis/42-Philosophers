/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:22:18 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/13 16:21:47 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

void	do_sleep(t_philo *philo)
{
	philo->status = SLEEPING;
	print_action(philo, "is sleeping");
	ft_multi_sleep(philo->table->time_sleep, philo->table);
	philo->status = THINKING;
	print_action(philo, "is thinking");
	if (philo->table->nb_philo % 2 == 1)
		usleep(1000);
}

static void	take_forks(t_philo *philo, int left, int right)
{
	if (philo->table->nb_philo == 1)
	{
		pthread_mutex_lock(&philo->table->mutex_forks[left]);
		print_action(philo, "has taken a fork");
		ft_multi_sleep(philo->table->time_die, philo->table);
		pthread_mutex_unlock(&philo->table->mutex_forks[left]);
		return ;
	}
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(&philo->table->mutex_forks[right]);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(&philo->table->mutex_forks[left]);
		print_action(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(&philo->table->mutex_forks[left]);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(&philo->table->mutex_forks[right]);
		print_action(philo, "has taken a fork");
	}
}

void	do_eat(t_philo *philo)
{
	int	left;
	int	right;

	left = philo->id;
	right = (philo->id + 1) % philo->table->nb_philo;
	take_forks(philo, left, right);
	if (philo->table->nb_philo == 1)
		return ;
	philo->status = EATING;
	print_action(philo, "is eating");
	pthread_mutex_lock(&philo->mutex_philo);
	philo->last_eat = get_time_ms();
	philo->nb_eat++;
	pthread_mutex_unlock(&philo->mutex_philo);
	ft_multi_sleep(philo->table->time_eat, philo->table);
	pthread_mutex_unlock(&philo->table->mutex_forks[left]);
	pthread_mutex_unlock(&philo->table->mutex_forks[right]);
	if (philo->table->nb_eat > 0 && is_everyone_eat(philo->table))
		set_status(philo->table, 0);
}
