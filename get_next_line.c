/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 10:10:25 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/30 12:23:19 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*to_new_locker(char *locker)
{
	char	*new_locker;
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (!locker)
		return (NULL);
	if (!has_newline(locker))
		return (free(locker), NULL);
	while (locker[i] != '\n')
		i++;
	i++;
	new_locker = malloc(strlen_gnl(locker) - i + 1);
	if (!new_locker)
		return (free(locker), NULL);
	while (locker[i])
	{
		new_locker[j] = locker[i];
		i++;
		j++;
	}
	new_locker[j] = '\0';
	free(locker);
	return (new_locker);
}

static char	*get_line_in_locker(char *locker)
{
	char	*line;
	int		i;

	i = 0;
	while (locker[i] && locker[i] != '\n')
		i++;
	if (!has_newline(locker))
		line = malloc(i + 1);
	else
		line = malloc(i + 2);
	if (!line)
		return (NULL);
	i = 0;
	while (locker[i] && locker[i] != '\n')
	{
		line[i] = locker[i];
		i++;
	}
	if (has_newline(locker))
	{
		line[i] = '\n';
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*read_to_nl(int fd, char *locker)
{
	char	*temp;
	ssize_t	i;

	temp = malloc((size_t)BUFFER_SIZE + 1);
	if (!temp)
		return (free(locker), NULL);
	while (!has_newline(locker))
	{
		i = read(fd, temp, BUFFER_SIZE);
		if (i < 0)
			return (double_freeyer(locker, temp), NULL);
		else if (i == 0)
			return (free(temp), locker);
		temp[i] = '\0';
		locker = strjoin_gnl(locker, temp);
		if (!locker)
			return (free(temp), NULL);
	}
	free(temp);
	return (locker);
}

char	*get_next_line(int fd)
{
	static char	*locker;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	locker = read_to_nl(fd, locker);
	if (!locker || !locker[0])
	{
		free(locker);
		locker = NULL;
		return (NULL);
	}
	line = get_line_in_locker(locker);
	if (!line)
	{
		free(locker);
		locker = NULL;
		return (NULL);
	}
	locker = to_new_locker(locker);
	return (line);
}
#include <fcntl.h>
#include <stdio.h>

int main()
{
	int	fd;
	char	*gnl;

	fd = open("text.txt", O_RDONLY);
	gnl = get_next_line(fd);
	while (gnl)
	{
		printf("%s", gnl);
		free(gnl);
		gnl = get_next_line(fd);
		
	}
	return (0);
}