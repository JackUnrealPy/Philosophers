/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agara <agara@student.42vienna.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/11 22:18:23 by agara             #+#    #+#             */
/*   Updated: 2024/09/13 13:29:01 by agara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

static int	getend(char const *str, char const *set)
{
	int	i;
	int	j;
	int	inset;
	int	len;

	inset = 1;
	len = ft_strlen(str);
	i = -1;
	while (++i < len && inset)
	{
		inset = 0;
		j = -1;
		while (set[++j])
		{
			if (str[len - i - 1] == set[j])
				inset = 1;
		}
	}
	return (i);
}

static int	getstart(char const *str, char const *set)
{
	int	i;
	int	j;
	int	inset;

	inset = 1;
	i = 0;
	while (str[i] && inset == 1)
	{
		inset = 0;
		j = 0;
		while (inset == 0 && set[j])
		{
			if (set[j++] == str[i])
				inset = 1;
		}
		i++;
	}
	return (i - 1);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	char	*res;
	int		start;
	int		end;
	int		i;

	if (!s1)
		return (NULL);
	if (!set || (ft_strlen(s1) == 0))
		return (ft_strdup(s1));
	start = getstart(s1, set);
	end = getend(s1, set);
	res = malloc(sizeof(char) * (ft_strlen(s1) - start - end + 2));
	if (!res)
		return (NULL);
	i = 0;
	while (i < ((int)ft_strlen(s1) - start - end + 1))
	{
		res[i] = s1[start + i];
		i++;
	}
	res[i] = '\0';
	return (res);
}
