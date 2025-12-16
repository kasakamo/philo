/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kasakamo <kasakamo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 07:21:50 by kasakamo          #+#    #+#             */
/*   Updated: 2025/12/06 11:20:18 by kasakamo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

pthread_mutex_t	forks[PHILO_COUNT];
pthread_t		philosophers[PHILO_COUNT];
struct timeval	start_time;

long	get_time_ms(void)
{
	struct timeval	now;
	gettimeofday(&now, NULL);
	return ((now.tv_sec * 1000) + (now.tv_usec / 1000));
}

long	timestamp(t_data *data)
{
	long	now;
	long	start;

	now = get_time_ms();
	start = (data->start_time.tv_sec * 1000) + (data->start_time.tv_usec / 1000);
	return (now - start);
}

void	print_state(t_philo *philo, const char *state)
{
	pthread_mutex_lock(&philo->data->print_lock);
	if (!philo->data->someone_died)
		printf("%ld %d %s\n", timestamp(philo->data), philo->id + 1, state);
	pthread_mutex_unlock(&philo->data->print_lock);
}

void	*monitor(void *arg)
{
	t_philo	*philos;
	t_data	*data;
	int		all_ate;
	int		i;
	long	now;

	philos = (t_philo *)arg;
	data = philos[0].data;
	while (1)
	{
		all_ate = 1;
		i = 0;
		while (i < data->philo_count)
		{
			now = get_time_ms();
			if ((now - philos[i].last_meal) > data->time_to_die)
			{
				pthread_mutex_lock(&data->print_lock);
				if (!data->someone_died)
					printf("%ld %d died 💀\n", timestamp(data), philos[i].id + 1);
				data->someone_died = 1;
				pthread_mutex_unlock(&data->print_lock);
				return (NULL);
			}
			if (data->must_eat_count != -1 && philos[i].eat_count < data->must_eat_count)
				all_ate = 0;
			i++;
		}
		if (data->must_eat_count != -1 && all_ate)
		{
			pthread_mutex_lock(&data->finish_lock);
			data->someone_died = 1;
			pthread_mutex_unlock(&data->finish_lock);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}

void	*routine(void *arg)
{
	t_philo	*philo;
	t_data	*data;
	int	left;
	int	right;

	philo = (t_philo *)arg;
	data = philo->data;
	left = philo->id;
	right = (philo->id + 1) % data->philo_count;
	if (philo->id % 2 == 1)
		usleep(1000);
	while (!data->someone_died)
	{
		if (philo->id == data->philo_count - 1)
		{
			pthread_mutex_lock(&data->forks[right]);
			print_state(philo, "has taken the right fork 🍴");
			pthread_mutex_lock(&data->forks[left]);
			print_state(philo, "has taken the left fork 🍴");
		}
		else
		{
			pthread_mutex_lock(&data->forks[left]);
			print_state(philo, "has taken the left fork 🍴");
			pthread_mutex_lock(&data->forks[right]);
			print_state(philo, "has taken the right fork 🍴");
		}
		print_state(philo, "is eating 🍝");
		philo->last_meal = get_time_ms();
		philo->eat_count++;
		usleep(data->time_to_eat * 1000);
		pthread_mutex_unlock(&data->forks[left]);
		pthread_mutex_unlock(&data->forks[right]);
		if (data->must_eat_count != -1 && philo->eat_count >= data->must_eat_count)
			break;
		print_state(philo, "is sleeping 😴");
		usleep(data->time_to_sleep * 1000);
		print_state(philo, "is thinking 🤔");
	}
	return (NULL);
}

int	main(int ac, char **av)
{
	t_data	data;
	int		i;

	if (ac != 5 && ac != 6)
		return (printf("Usage: ./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]\n"), 1);
	data.philo_count = ft_atoi(av[1]);
	data.time_to_die = ft_atoi(av[2]);
	data.time_to_eat = ft_atoi(av[3]);
	data.time_to_sleep = ft_atoi(av[4]);
	data.must_eat_count = (ac == 6) ? ft_atoi(av[5]) : -1;
	data.someone_died = 0;
	data.finished_count = 0;
	gettimeofday(&data.start_time, NULL);

	data.forks = malloc(sizeof(pthread_mutex_t) * data.philo_count);
	i = 0;
	while (i < data.philo_count)
		pthread_mutex_init(&data.forks[i++], NULL);
	pthread_mutex_init(&data.print_lock, NULL);
	pthread_mutex_init(&data.finish_lock, NULL);

	t_philo	philos[data.philo_count];
	i = 0;
	while (i < data.philo_count)
	{
		philos[i].id = i;
		philos[i].data = &data;
		philos[i].last_meal = get_time_ms();
		philos[i].eat_count = 0;
		pthread_create(&philos[i].thread, NULL, routine, &philos[i]);
		i++;
	}
	pthread_t	monitor_thread;
	pthread_create(&monitor_thread, NULL, monitor, philos);

	i = 0;
	while (i < data.philo_count)
		pthread_join(philos[i++].thread, NULL);
	pthread_join(monitor_thread, NULL);

	i = 0;
	while (i < data.philo_count)
		pthread_mutex_destroy(&data.forks[i++]);
	pthread_mutex_destroy(&data.print_lock);
	pthread_mutex_destroy(&data.finish_lock);
	free(data.forks);
}
