/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kasakamo <kasakamo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 16:40:02 by kasakamo          #+#    #+#             */
/*   Updated: 2026/01/23 17:00:19 by kasakamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time_ms(void)
{
	struct timeval	tv;
	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

long	timestamp(t_data *data)
{
	return (get_time_ms() - data->start_time);
}

void	precise_sleep(long ms, t_data *data)
{
	long	start;

	start = get_time_ms();
	while (1)
	{
		pthread_mutex_lock(&data->death);
		if (data->someone_died)
		{
			pthread_mutex_unlock(&data->death);
			break;
		}
		pthread_mutex_unlock(&data->death);
		if (get_time_ms() - start >= ms)
			break;
		usleep(500);
	}
}

void	print_state(t_philo *philo, const char *state)
{
	pthread_mutex_lock(&philo->data->print);
	pthread_mutex_lock(&philo->data->death);
	if (!philo->data->someone_died)
		printf("%ld %d %s\n", timestamp(philo->data), philo->id + 1, state);
	pthread_mutex_unlock(&philo->data->death);
	pthread_mutex_unlock(&philo->data->print);
}
