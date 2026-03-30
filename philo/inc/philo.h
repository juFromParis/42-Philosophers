/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 09:24:27 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/09 12:14:46 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <pthread.h>
# include <limits.h>
# include <sys/time.h>

# define THINKING  0
# define EATING    1
# define SLEEPING  2
# define DEAD      3

typedef enum e_type
{
	T_CHAR,
	T_CHAR_TAB,
	T_INT,
	T_INT_TAB,
	T_TABLE,
	T_PHILO,
	T_MUTEX
}	t_type;

typedef struct s_malloc
{
	char			*name;
	void			*address;
	t_type			type;
	char			*type_name;
	size_t			size;
	struct s_malloc	*next;
}	t_malloc;

typedef struct s_philo
{
	int				id;
	int				status;
	pthread_t		thread;
	pthread_mutex_t	mutex_philo;
	long			last_eat;
	int				nb_eat;
	struct s_table	*table;
}	t_philo;

typedef struct s_table
{
	t_malloc		**malloc_list;
	int				status;
	pthread_mutex_t	mutex_status;
	long			time_start;
	pthread_mutex_t	mutex_print;
	int				nb_philo;
	int				nb_eat;
	long			time_die;
	long			time_eat;
	long			time_sleep;
	pthread_t		thread;
	pthread_mutex_t	*mutex_forks;
	t_philo			*philo;
}	t_table;

// LIB
int		ft_isdigit(int c);
long	ft_atoi(const char *str);
int		ft_strlen(char *str);
char	*ft_strdup(t_malloc **list, char *src);
void	*ft_malloc(t_malloc **list, t_type type, size_t nb);
void	free_all(t_malloc **list);
void	print_all_malloc(t_malloc *list);

// CHECK ARGS
int		is_valid_args(int ac, char **av);

// TIME

long	get_time_ms(void);
void	ft_multi_sleep(long ms, t_table *t);
long	time_from_start(t_table *table);

// INIT
void	init_table(t_malloc **malloc_list, t_table *table, char **av);
void	threads_start(t_table *table);

// STATUS
int		is_everyone_eat(t_table *table);
int		get_status(t_table *table);
void	set_status(t_table *table, int value);

// ACTIONS
void	do_eat(t_philo *philo);
void	do_sleep(t_philo *philo);

// PRINT
void	print_action(t_philo *philo, char *msg);
void	print_death(t_philo *philo);

#endif