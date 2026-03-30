/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:31:09 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/09 11:02:35 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

void	ft_multi_sleep(long ms, t_table *table)
{
	long	start;

	start = get_time_ms();
	while (get_status(table) == 1 && get_time_ms() - start < ms)
		usleep(50);
}

long	get_time_ms(void)
{
	struct timeval	value;

	gettimeofday(&value, NULL);
	return (value.tv_sec * 1000 + value.tv_usec / 1000);
}

long	time_from_start(t_table *table)
{
	return (get_time_ms() - table->time_start);
}
