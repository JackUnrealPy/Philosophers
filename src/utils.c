/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agara <agara@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 17:46:04 by agara             #+#    #+#             */
/*   Updated: 2025/07/22 19:29:04 by agara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

pthread_t	**thread_init(int count)
{
	pthread_t	**threads;
	int			i;

	threads = malloc(sizeof(pthread_t *) * count);
	if (!threads)
		return (NULL);
	i = -1;
	while (++i < count)
	{
		threads[i] = malloc(sizeof(pthread_t));
		if (!threads[i])
		{
			while (--i > -1)
				free(threads[i]);
			return (printf("allocation failure"), free(threads), NULL);
		}
	}
	return (threads);
}

t_philo	*create_philo(int *input, t_fork **forks, int id)
{
	t_philo	*philo;

	philo = malloc(sizeof(t_philo));
	if (!philo)
		return (NULL);
	philo->id = id;
	philo->leftfork = forks[id - 1];
	if (input[0] == id)
		philo->rightfork = forks[0];
	else
		philo->rightfork = forks[id];
	philo->timetoeat = input[2];
	philo->timetosleep = input[3];
	philo->timetodie = input[1];
	philo->meals_had = 0;
	return (philo);
}

long	get_timestamp(long starttime)
{
	struct timeval	tv;
	long			currenttime;

	gettimeofday(&tv, NULL);
	currenttime = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
	return (currenttime - starttime);
}

int	am_i_dead(t_philo *philo)
{
	long	time;	

	pthread_mutex_lock(philo->printlock);
	time = get_timestamp(philo->starttime);
	if ((time - philo->lasteat) >= philo->timetodie)
	{
		if (*(philo->dead))
		{
			pthread_mutex_unlock(philo->printlock);
			return (1);
		}
		printf("%ld %d died\n", time, philo->id);
		*(philo->dead) = 1;
		pthread_mutex_unlock(philo->printlock);
		return (1);
	}
	pthread_mutex_unlock(philo->printlock);
	return (0);
}

int	am_i_hungry(t_philo *philo)
{
	long	time;

	time = get_timestamp(philo->starttime);
	if ((time - philo->lasteat) > ((philo->timetodie - philo->timetoeat) / 2))
		return (2);
	if (philo->id % 2)
		return (1);
	return (0);
}
