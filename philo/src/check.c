/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/09 11:09:55 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/09 11:10:09 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

int	is_only_pos(int ac, char **av)
{
	int	i;

	i = 1;
	while (i < ac)
	{
		if (ft_atoi(av[i]) <= 0)
		{
			printf("the parameters must be positive only.\n");
			return (1);
		}
		i++;
	}
	return (0);
}

int	is_only_num(int ac, char **av)
{
	int	i;
	int	j;

	i = 1;
	while (i < ac)
	{
		j = 0;
		while (av[i][j])
		{
			if (!ft_isdigit(av[i][j]))
			{
				printf("The parameters must be purely numeric and positive.\n");
				return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

int	is_valid_args(int ac, char **av)
{
	if (is_only_num(ac, av))
		return (1);
	if (is_only_pos(ac, av))
		return (1);
	return (0);
}
