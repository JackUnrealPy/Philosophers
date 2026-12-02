/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agara <agara@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 17:27:09 by agara             #+#    #+#             */
/*   Updated: 2025/08/02 14:24:23 by agara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

static void	*sym(void *philo)
{
	long	time;

	time = get_timestamp(((t_philo *)philo)->starttime);
	if (time < 0)
		usleep(time * -1 * 1000);
	while (1)
	{
		if (am_i_dead((t_philo *)philo))
			return (NULL);
		if (can_eat(philo))
		{
			eat((t_philo *)philo);
			ft_sleep((t_philo *)philo);
		}
		else if (am_i_sleepy((t_philo *)philo))
			ft_sleep((t_philo *)philo);
	}
	return (NULL);
}

static int	checkmeal(t_data *data, int i)
{
	pthread_mutex_lock(data->philos[i]->meallock);
	if (((t_data *)data)->philos[i]->meals_had
		< ((t_data *)data)->input[4])
	{
		pthread_mutex_unlock(data->philos[i]->meallock);
		return (1);
	}
	pthread_mutex_unlock(data->philos[i]->meallock);
	return (0);
}

static void	*monitor(void *data)
{
	int	i;

	if (((t_data *)data)->input[4] == -1)
		return (NULL);
	while (1)
	{
		pthread_mutex_lock(((t_data *)data)->printlock);
		if (*(((t_data *)data)->dead))
			return (pthread_mutex_unlock(((t_data *)data)->printlock), NULL);
		pthread_mutex_unlock(((t_data *)data)->printlock);
		i = -1;
		while (((t_data *)data)->input[0] > ++i)
		{
			if (checkmeal((t_data *)data, i))
				break ;
		}
		if (((t_data *)data)->input[0] == i)
		{
			pthread_mutex_lock(((t_data *)data)->printlock);
			*(((t_data *)data)->dead) = 1;
			pthread_mutex_unlock(((t_data *)data)->printlock);
			return (NULL);
		}
	}
}

static void	start_sym(t_data *data, pthread_t **threads, int *input)
{
	struct timeval	tv;
	int				i;

	gettimeofday(&tv, NULL);
	i = -1;
	while (++i < input[0])
	{
		data->philos[i]->starttime = (tv.tv_sec * 1000)
			+ (tv.tv_usec / 1000) + data->input[0];
		data->philos[i]->lasteat = 0;
		data->philos[i]->lastslept = 0;
		if (pthread_create(threads[i], NULL, &sym, (data->philos)[i]))
		{
			set_dead(data->printlock, data->dead);
			while (--i >= 0)
				pthread_join(*(threads[i]), NULL);
			return ;
		}
	}
	if (pthread_create(threads[i], NULL, &monitor, data))
		set_dead(data->printlock, data->dead);
	i = -1;
	while (++i < (input[0] + 1))
		pthread_join(*(threads[i]), NULL);
}

int	main(int argc, char **argv)
{
	t_data			*data;	
	pthread_t		**threads;
	int				*input;
	int				flag;

	flag = parse(argc, argv, &input);
	if (!flag)
		return (1);
	if (flag == -1)
		return (free(input), 0);
	threads = thread_init(input[0] + 1);
	if (!threads)
		return (free(input), 1);
	data = init(input);
	if (!data)
		return (free_array((void **)threads, input[0] + 1), free(input), 1);
	start_sym(data, threads, input);
	cleanup(data, input, threads);
}
