/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kasakamo <kasakamo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 07:22:51 by kasakamo          #+#    #+#             */
/*   Updated: 2026/01/23 17:36:23 by kasakamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>

typedef struct s_data t_data;

typedef struct s_philo
{
	int				id;
	int				eat_count;
	long			last_meal;
	pthread_t		thread;
	pthread_mutex_t	*left;
	pthread_mutex_t	*right;
	t_data			*data;
}	t_philo;

typedef struct s_data
{
	int				philo_cnt;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat;
	int				someone_died;
	long			start_time;
	pthread_mutex_t	print;
	pthread_mutex_t	death;
	pthread_mutex_t	*forks;
	t_philo			*philos;
}	t_data;

#endif

int		ft_atoi(const char *nptr);
long	get_time_ms(void);
long	timestamp(t_data *data);
void	precise_sleep(long ms, t_data *data);
void	print_state(t_philo *philo, const char *state);
void	*routine(void *arg);
void	*monitor(void *arg);
