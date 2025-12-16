/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kasakamo <kasakamo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 07:22:51 by kasakamo          #+#    #+#             */
/*   Updated: 2025/11/12 11:29:21 by kasakamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>

# define PHILO_COUNT 5

typedef struct s_data
{
	int				philo_count;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat_count;
	int				someone_died;
	int				finished_count;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	finish_lock;
	struct timeval	start_time;
}	t_data;

typedef struct s_philo
{
	int			id;
	pthread_t	thread;
	long		last_meal;
	int			eat_count;
	t_data		*data;
}	t_philo;

#endif

int	ft_atoi(const char *nptr);
