/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sleep.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agara <agara@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 17:48:14 by agara             #+#    #+#             */
/*   Updated: 2025/06/16 18:27:46 by agara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

int	am_i_sleepy(t_philo *philo)
{
	if ((philo->lasteat) > philo->lastslept)
		return (1);
	return (0);
}

void	ft_sleep(t_philo *philo)
{
	long	time;

	pthread_mutex_lock(((t_philo *)philo)->printlock);
	time = get_timestamp(((t_philo *)philo)->starttime);
	if (*(philo->dead))
	{
		pthread_mutex_unlock(philo->printlock);
		return ;
	}
	printf("%ld %d is sleeping\n", time, ((t_philo *)philo)->id);
	pthread_mutex_unlock(((t_philo *)philo)->printlock);
	((t_philo *)philo)->lastslept = time;
	usleep(((t_philo *)philo)->timetosleep * 1000);
	pthread_mutex_lock(((t_philo *)philo)->printlock);
	time = get_timestamp(((t_philo *)philo)->starttime);
	if (*(philo->dead))
	{
		pthread_mutex_unlock(philo->printlock);
		return ;
	}
	printf("%ld %d is thinking\n", time, ((t_philo *)philo)->id);
	pthread_mutex_unlock(((t_philo *)philo)->printlock);
}
