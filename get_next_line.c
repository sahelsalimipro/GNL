/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssalimi <ssalimi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 15:09:43 by ssalimi           #+#    #+#             */
/*   Updated: 2026/05/22 22:34:46 by ssalimi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static	char	*read_and_store(int fd, char	*reserve)
{
	char	*tmp;
	char	*buffer;
	ssize_t	bytes_read;

	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	bytes_read = -1;
	while (bytes_read != 0 && !ft_strchr(reserve, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(reserve);
			free(buffer);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
		tmp = ft_strjoin(reserve, buffer);
		free(reserve);
		reserve = tmp;
	}
	free(buffer);
	return (reserve);
}

static	char	*get_line(char	*reserve)
{
	size_t	i;

	i = 0;
	if (!reserve || !*reserve)
	{
		reserve = NULL;
		return (NULL);
	}
	while (reserve[i] && reserve[i] != '\n')
		i++;
	return (ft_substr(reserve, 0, i + (reserve[i] == '\n')));
}

static	char	*update_buffer(char *reserve)
{
	size_t	i;
	char	*tmp;

	i = 0;
	while (reserve[i] && reserve[i] != '\n')
		i++;
	if (!reserve || !*reserve)
	{
		free(reserve);
		return (NULL);
	}
	tmp = ft_substr(reserve, i + 1, ft_strlen(reserve) - i - 1);
	free(reserve);
	return (tmp);
}

char	*get_next_line(int fd)
{
	static char	*reserve;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!reserve)
		reserve = ft_strdup("");
	reserve = read_and_store(fd, reserve);
	if (!reserve || !*reserve)
	{
		free(reserve);
		reserve = NULL;
		return (NULL);
	}
	line = get_line(reserve);
	reserve = update_buffer(reserve);
	return (line);
}
