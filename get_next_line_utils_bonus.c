/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 10:14:43 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/30 11:34:50 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	strlen_gnl(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

int	has_newline(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		if (str[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

void	double_freeyer(char *a, char *b)
{
	free(a);
	free(b);
}

char	*strjoin_gnl(char *locker, char *temp)
{
	char	*new_locker;
	int		i;
	int		j;

	i = 0;
	j = 0;
	new_locker = malloc(strlen_gnl(locker) + strlen_gnl(temp) + 1);
	if (!new_locker)
		return (free(locker), NULL);
	if (locker)
	{
		while (locker[i])
		{
			new_locker[i] = locker[i];
			i++;
		}
	}
	while (temp[j])
	{
		new_locker[i] = temp[j];
		i++;
		j++;
	}
	new_locker[i] = '\0';
	return (free(locker), new_locker);
}
