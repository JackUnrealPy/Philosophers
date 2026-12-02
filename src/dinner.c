/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agara <agara@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 17:48:14 by agara             #+#    #+#             */
/*   Updated: 2025/08/02 14:39:53 by agara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

int	grabfork(t_fork *fork)
{
	int	hasfork;

	hasfork = 0;
	pthread_mutex_lock(fork->lock);
	if (fork->ontable)
	{
		fork->ontable = 0;
		hasfork = 1;
	}
	pthread_mutex_unlock(fork->lock);
	return (hasfork);
}

int	putfork(t_fork *fork)
{
	pthread_mutex_lock(fork->lock);
	fork->ontable = 1;
	pthread_mutex_unlock(fork->lock);
	return (0);
}

static void	starving(t_philo *philo)
{
	int		hasleft;
	int		hasright;

	hasleft = 0;
	hasright = 0;
	while (!hasleft || !hasright)
	{
		if (am_i_dead(philo))
			return ;
		if (!hasright)
			hasright = grabfork(philo->rightfork);
		if (!hasleft)
			hasleft = grabfork(philo->leftfork);
	}
}

int	can_eat(t_philo *philo)
{
	int		hasleft;
	int		hasright;
	int		hungry;

	hungry = am_i_hungry(philo);
	if (!hungry)
		return (0);
	else if (hungry == 2)
		return (starving(((t_philo *)philo)), 1);
	else
	{
		hasleft = grabfork(((t_philo *)philo)->leftfork);
		if (hasleft)
		{
			hasright = grabfork(((t_philo *)philo)->rightfork);
			if (!hasright)
				hasleft = putfork(((t_philo *)philo)->leftfork);
		}
		if (hasleft && hasright)
			return (1);
	}
	return (0);
}

void	eat(t_philo *philo)
{
	long	time;

	pthread_mutex_lock(((t_philo *)philo)->printlock);
	time = get_timestamp(((t_philo *)philo)->starttime);
	if (((time - philo->lasteat) >= philo->timetodie) || (*philo->dead))
	{
		if (!(*philo->dead))
			printf("%ld %d died\n", time, philo->id);
		*(philo->dead) = 1;
		pthread_mutex_unlock(((t_philo *)philo)->printlock);
		return ;
	}
	printf("%ld %d has taken a fork\n", time, ((t_philo *)philo)->id);
	printf("%ld %d has taken a fork\n", time, ((t_philo *)philo)->id);
	printf("%ld %d is eating\n", time, ((t_philo *)philo)->id);
	pthread_mutex_unlock(((t_philo *)philo)->printlock);
	pthread_mutex_lock((philo)->meallock);
	philo->meals_had++;
	pthread_mutex_unlock((philo)->meallock);
	((t_philo *)philo)->lasteat = time;
	usleep(((t_philo *)philo)->timetoeat * 1000);
	putfork(((t_philo *)philo)->leftfork);
	putfork(((t_philo *)philo)->rightfork);
}
