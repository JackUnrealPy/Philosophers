/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   terminate.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agara <agara@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 17:40:29 by agara             #+#    #+#             */
/*   Updated: 2025/08/02 14:22:17 by agara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	close_mutexes(pthread_mutex_t **mutexes, int count)
{
	int	i;

	i = -1;
	while (++i < count)
	{
		pthread_mutex_destroy(mutexes[i]);
		free(mutexes[i]);
	}
	free(mutexes);
	mutexes = NULL;
}

void	free_array(void **arr, int count)
{
	int	i;

	i = -1;
	while (++i < count)
		free(arr[i]);
	free(arr);
	arr = NULL;
}

void	cleanup(t_data *data, int *input, pthread_t **threads)
{
	close_mutexes(data->mutexes, ((input[0] + 1) * 2) + 1);
	free_array((void **)data->philos, input[0]);
	free_array((void **)data->forks, input[0]);
	free_array((void **)threads, input[0] + 1);
	free(data->dead);
	free(data);
	free(input);
}

void	set_dead(pthread_mutex_t *printlock, int *dead)
{
	pthread_mutex_lock(printlock);
	*dead = 1;
	pthread_mutex_unlock(printlock);
}
