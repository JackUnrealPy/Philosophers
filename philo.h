/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agara <agara@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 17:23:32 by agara             #+#    #+#             */
/*   Updated: 2025/08/02 14:22:43 by agara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <limits.h>
# include <pthread.h>
# include <unistd.h>
# include <sys/time.h>

typedef struct s_philo
{
	int				id;
	long			starttime;
	int				*dead;
	int				meals_had;
	pthread_mutex_t	*meallock;
	pthread_mutex_t	*printlock;
	struct s_fork	*leftfork;
	struct s_fork	*rightfork;
	int				lasteat;
	int				lastslept;
	int				timetoeat;
	int				timetosleep;
	int				timetodie;
}	t_philo;

typedef struct s_fork
{
	int				ontable;
	pthread_mutex_t	*lock;
}	t_fork;

typedef struct s_data
{
	int				*dead;
	int				*input;
	struct s_fork	**forks;
	pthread_mutex_t	**mutexes;
	pthread_mutex_t	*printlock;
	t_philo			**philos;
}	t_data;

int			parse(int argc, char **argv, int **input);
t_philo		*create_philo(int *input, t_fork **forks, int id);
pthread_t	**thread_init(int count);

t_data		*init(int *input);
int			grabfork(t_fork *fork);
int			putfork(t_fork *fork);
long		get_timestamp(long starttime);
int			am_i_dead(t_philo *philo);
int			am_i_hungry(t_philo *philo);

void		eat(t_philo *philo);
int			can_eat(t_philo *philo);

void		ft_sleep(t_philo *philo);
int			am_i_sleepy(t_philo *philo);

void		close_mutexes(pthread_mutex_t **mutexes, int count);
void		free_array(void **arr, int count);
void		cleanup(t_data *data, int *input, pthread_t **threads);
void		set_dead(pthread_mutex_t *printlock, int *dead);

size_t		ft_strlen(const char *s);
char		*ft_strdup(const char *str);
int			ft_atoi(const char *str);
char		*ft_itoa(int n);
char		*ft_strtrim(char const *s1, char const *set);
int			ft_strcmp(char *s1, char *s2);
#endif