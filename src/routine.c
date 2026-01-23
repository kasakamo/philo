/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kasakamo <kasakamo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 16:43:49 by kasakamo          #+#    #+#             */
/*   Updated: 2026/01/23 17:37:58 by kasakamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_state(t_philo *philo, const char *state);

void	take_forks(t_philo *p)
{
	if (p->id % 2)
	{
		pthread_mutex_lock(p->right);
		// print_state(p, "has taken the right fork");
		pthread_mutex_lock(p->left);
		// print_state(p, "has taken the left fork");
	}
	else
	{
		pthread_mutex_lock(p->left);
		// print_state(p, "has taken the left fork");
		pthread_mutex_lock(p->right);
		// print_state(p, "has taken the right fork");
	}
}

void	eat(t_philo *p)
{
	take_forks(p);
	print_state(p, "is eating");
	p->last_meal = get_time_ms();
	p->eat_count++;
	precise_sleep(p->data->time_to_eat, p->data);
	pthread_mutex_unlock(p->left);
	pthread_mutex_unlock(p->right);
}

void	*routine(void *arg)
{
	t_philo	*p;

	p = (t_philo *)arg;
	if (!p->id % 2)
		usleep(1000);
	while (1)
	{
		eat(p);
		print_state(p, "is sleeping");
		precise_sleep(p->data->time_to_sleep, p->data);
		print_state(p, "is thinking");
	}
	return (NULL);
}
