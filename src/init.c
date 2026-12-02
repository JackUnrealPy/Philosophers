/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agara <agara@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 17:40:29 by agara             #+#    #+#             */
/*   Updated: 2025/06/16 17:45:36 by agara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

static pthread_mutex_t	**init_mutex(int *input)
{
	pthread_mutex_t	**mutexes;
	int				i;

	mutexes = malloc(sizeof(pthread_mutex_t *) * (((input[0] + 1) * 2) + 1));
	if (!mutexes)
		return (printf("allocation failure"), NULL);
	i = -1;
	while (++i < ((input[0] + 1) * 2) + 1)
	{
		mutexes[i] = malloc(sizeof(pthread_mutex_t));
		if (!mutexes[i])
		{
			while (--i >= 0)
			{
				pthread_mutex_destroy(mutexes[i]);
				free(mutexes[i]);
			}
			return (printf("allocation failure"), free(mutexes), NULL);
		}
		pthread_mutex_init(mutexes[i], NULL);
	}
	return (mutexes);
}

static t_fork	**init_fork(int *input, pthread_mutex_t **mutexes)
{
	t_fork			**forks;
	int				i;

	forks = malloc(sizeof(t_fork *) * (input[0]));
	if (!forks)
		return (printf("allocation failure"), NULL);
	i = -1;
	while (++i < input[0])
	{
		forks[i] = malloc(sizeof(t_fork));
		if (!forks[i])
		{
			while (--i >= 0)
				free(forks[i]);
			return (printf("allocation failure"), free(forks), NULL);
		}
		forks[i]->ontable = 1;
		forks[i]->lock = mutexes[i + 1];
	}
	return (forks);
}

static t_philo	**init_philo(int *input, t_fork **forks)
{
	t_philo			**philos;
	int				i;

	philos = malloc(sizeof(t_philo *) * input[0]);
	if (!philos)
		return (printf("allocation failure"), NULL);
	i = -1;
	while (++i < input[0])
	{
		philos[i] = create_philo(input, forks, i + 1);
		if (!philos[i])
		{
			while (--i > -1)
				free(philos[i]);
			return (printf("allocation failure"), free(philos), NULL);
		}
	}
	return (philos);
}

static t_data	*init_data(int *input, t_philo **philos,
		pthread_mutex_t **mutexes, t_fork **forks)
{
	t_data	*data;
	int		i;

	data = malloc(sizeof(t_data));
	if (!data)
		return (NULL);
	data->dead = malloc(sizeof(int));
	if (!data->dead)
		return (free(data), NULL);
	*(data->dead) = 0;
	data->printlock = mutexes[0];
	data->forks = forks;
	data->mutexes = mutexes;
	i = -1;
	while (++i < input[0])
	{
		philos[i]->meallock = mutexes[input[0] + 1 + i];
		philos[i]->printlock = mutexes[0];
		philos[i]->dead = data->dead;
	}
	data->philos = philos;
	data->input = input;
	return (data);
}

t_data	*init(int *input)
{
	t_philo			**philos;
	pthread_mutex_t	**mutexes;
	t_fork			**forks;
	t_data			*data;

	mutexes = init_mutex(input);
	if (!mutexes)
		return (NULL);
	forks = init_fork(input, mutexes);
	if (!forks)
		return (close_mutexes(mutexes, ((input[0] + 1) * 2) + 1), NULL);
	philos = init_philo(input, forks);
	if (!philos)
	{
		close_mutexes(mutexes, ((input[0] + 1) * 2) + 1);
		return (free_array((void **)forks, input[0]), NULL);
	}
	data = init_data(input, philos, mutexes, forks);
	if (!data)
	{
		close_mutexes(mutexes, ((input[0] + 1) * 2) + 1);
		free_array((void **)forks, input[0]);
		return (free_array((void **)philos, input[0]), NULL);
	}
	return (data);
}
