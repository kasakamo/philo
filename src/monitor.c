/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kasakamo <kasakamo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 17:00:55 by kasakamo          #+#    #+#             */
/*   Updated: 2026/01/23 17:12:28 by kasakamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*monitor(void *arg)
{
	t_data	*d;
	int		i;

	d = (t_data *)arg;
	while (1)
	{
		i = -1;
		while (++i < d->philo_cnt)
		{
			if (get_time_ms() - d->philos[i].last_meal > d->time_to_die)
			{
				pthread_mutex_lock(&d->death);
				d->someone_died = 1;
				pthread_mutex_unlock(&d->death);
				pthread_mutex_lock(&d->print);
				printf("%ld %d died\n", timestamp(d), d->philos[i].id + 1);
				pthread_mutex_unlock(&d->print);
				return (NULL);
			}
		}
		i = -1;
		while (++i < d->philo_cnt)
			if (d->philos[i].eat_count < d->must_eat)
				break;
		if (i == d->philo_cnt)
			return (NULL);
		usleep(500);
	}
}
