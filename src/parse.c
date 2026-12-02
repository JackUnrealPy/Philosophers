/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agara <agara@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 17:27:03 by agara             #+#    #+#             */
/*   Updated: 2025/07/22 19:33:22 by agara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

static int	checkarg(char *arg)
{
	char	*trimmed;
	char	*processed;

	trimmed = ft_strtrim(arg, "\t\n \b\v\f\r");
	if (!trimmed)
		return (-1);
	processed = ft_itoa(ft_atoi(arg));
	if (!processed)
		return (free(trimmed), -1);
	if (ft_strcmp(processed, trimmed) || ft_atoi(arg) < 0)
		return (free(trimmed), free(processed), 0);
	free(trimmed);
	free(processed);
	return (1);
}

int	parse(int argc, char **argv, int **input)
{
	int	i;

	if (argc != 5 && argc != 6)
		return (printf("Bad argument count"), 0);
	i = 0;
	while (++i < argc)
	{
		if (checkarg(argv[i]) == 0)
			return (printf("%s bad argument", argv[i]), 0);
		if (checkarg(argv[i]) == -1)
			return (printf("allocation failure"), 0);
	}
	*input = malloc(sizeof(int) * 5);
	i = 0;
	if (!input)
		return (-1);
	while (++i < argc)
		(*input)[i - 1] = ft_atoi(argv[i]);
	if (*input[0] >= 200)
		return (printf("Too many philosophers!"), 0);
	if (argc == 5)
		(*input)[4] = -1;
	return (1);
}
