/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: armeneze <armeneze@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 09:08:14 by armeneze          #+#    #+#             */
/*   Updated: 2025/09/11 10:26:20 by armeneze         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stddef.h>

#include <stdio.h>

char	*line_after_n(char *buffer_rest)
{
	char	*newline_pos;
	char	*remaining_line;
	int		remaining_len;

	newline_pos = ft_strchr(buffer_rest, '\n');
	if (newline_pos == NULL || *(newline_pos + 1) == '\0')
	{
		free(buffer_rest);
		return (NULL);
	}
	remaining_len = ft_strlen(newline_pos);
	remaining_line = malloc(sizeof(char) * (remaining_len));
	if (remaining_line == NULL)
	{
		free(buffer_rest);
		return (NULL);
	}
	ft_strncpy(remaining_line, newline_pos + 1, ft_strlen(newline_pos));
	free(buffer_rest);
	return (remaining_line);
}

char	*line_before_n(char *string)
{
	char	*newline_pos;
	char	*end_of_line;
	char	*result;
	size_t	len;

	newline_pos = ft_strchr(string, '\n');
	if (newline_pos)
		end_of_line = newline_pos;
	else
		end_of_line = ft_strchr(string, '\0');
	if (*string == '\0')
		return (NULL);
	len = end_of_line - string + 1;
	result = malloc(sizeof(char) * (len + 1));
	if (!result)
		return (NULL);
	ft_strncpy(result, string, len);
	result[len] = '\0';
	return (result);
}

char	*ft_strjoin_free(char *buffer_rest, char *buffer)
{
	char	*result;

	if (buffer == NULL)
		return (buffer_rest);
	result = ft_strjoin(buffer_rest, buffer);
	free(buffer_rest);
	return (result);
}

static int	read_until_newline(int fd, char **buffer_rest)
{
	char	*temp_buffer;
	int		bytes_read;

	temp_buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!temp_buffer)
		return (0);
	bytes_read = 1;
	while (bytes_read > 0 && !ft_strchr(*buffer_rest, '\n'))
	{
		bytes_read = read(fd, temp_buffer, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(temp_buffer);
			return (0);
		}
		temp_buffer[bytes_read] = '\0';
		*buffer_rest = ft_strjoin_free(*buffer_rest, temp_buffer);
		if (!*buffer_rest)
		{
			free(temp_buffer);
			return (0);
		}
	}
	free(temp_buffer);
	return (1);
}

char	*get_next_line(int fd)
{
	static char	*buffer_rest;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!read_until_newline(fd, &buffer_rest))
		return (NULL);
	if (!buffer_rest)
		return (NULL);
	line = line_before_n(buffer_rest);
	if (!line)
	{
		free(buffer_rest);
		buffer_rest = NULL;
		return (NULL);
	}
	buffer_rest = line_after_n(buffer_rest);
	return (line);
}
// valgrind --vgdb-error=0 --show-leak-kinds=all --leak-check=full ./a.out
// gdb -tui ./a.out
