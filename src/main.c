/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kasakamo <kasakamo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 07:21:50 by kasakamo          #+#    #+#             */
/*   Updated: 2026/01/23 17:35:13 by kasakamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	init_data(t_data *d)
{
	int	i;

	d->forks = malloc(sizeof(pthread_mutex_t) * d->philo_cnt);
	d->philos = malloc(sizeof(t_philo) * d->philo_cnt);
	pthread_mutex_init(&d->print, NULL);
	pthread_mutex_init(&d->death, NULL);
	i = -1;
	while (++i < d->philo_cnt)
		pthread_mutex_init(&d->forks[i], NULL);
	i = -1;
	while (++i < d->philo_cnt)
	{
		d->philos[i].id = i;
		d->philos[i].eat_count = 0;
		d->philos[i].last_meal = d->start_time;
		d->philos[i].left = &d->forks[i];
		d->philos[i].right = &d->forks[(i + 1) % d->philo_cnt];
		d->philos[i].data = d;
	}
}

int	main(int ac, char **av)
{
	t_data		d;
	pthread_t	mon;
	int			i;

	if (ac != 5 && ac != 6)
		return (printf("Usage: ./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]\n"), 1);
	d.philo_cnt = ft_atoi(av[1]);
	d.time_to_die = ft_atoi(av[2]);
	d.time_to_eat = ft_atoi(av[3]);
	d.time_to_sleep = ft_atoi(av[4]);
	d.must_eat = (ac == 6) ? ft_atoi(av[5]) : -1;
	d.someone_died = 0;
	d.start_time = get_time_ms();

	init_data(&d);

	i = -1;
	while (++i < d.philo_cnt)
		pthread_create(&d.philos[i].thread, NULL, routine, &d.philos[i]);

	pthread_create(&mon, NULL, monitor, &d);
	pthread_join(mon, NULL);
}
