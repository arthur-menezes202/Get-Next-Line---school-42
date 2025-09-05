/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: armeneze <armeneze@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 09:08:14 by armeneze          #+#    #+#             */
/*   Updated: 2025/09/05 11:09:06 by armeneze         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stddef.h>

char	*line_after_n(char *string)
{
	int		count;
	int		local_n;
	char	*result;

	count = 0;
	while (string[count] != '\0')
	{
		if (string[count] == '\n')
		{
			local_n = count;
			break ;
		}
		count ++;
	}
	result = malloc((ft_strlen(string) - local_n) * sizeof(char));
	count = 0;
	while (count < ft_strlen(string) - local_n - 1)
	{
		result[count] = string[count + local_n + 1];
		count ++;
	}
	result[count] = '\0';
	//free(string);
	return (result);
}

char	*line_before_n(char *string)
{
	int		count;
	int		local_n;
	char	*result;

	count = 0;
	while (string[count] != '\0')
	{
		if (string[count] == '\n')
		{
			local_n = count;
			break ;
		}
		count ++;
	}
	result = malloc((local_n + 2) * sizeof(char));
	count = 0;
	while (count < local_n + 1)
	{
		result[count] = string[count];
		count ++;
	}
	result[count] = '\0';
	return (result);
}

char	*test_if_yes_return_n_else_0(char **buffer_rest)
{
	char	*line;
	char	*temp_rest;

	if (ft_strchr(*buffer_rest, '\n'))
	{
		line = line_before_n(*buffer_rest);
		temp_rest = line_after_n(*buffer_rest);
		*buffer_rest = temp_rest;
		return (line);
	}
	return (NULL);
}

char	*ft_strjoin_free(char *buffer_rest, char *buffer)
{
	char	*result;

	result = ft_strjoin(buffer_rest, buffer);
	free(buffer_rest);
	return (result);
}

char	*get_next_line(int fd)
{
	static char	*buffer_rest;
	char		*buffer;
	int			bytes_read;
	char		*temp;

	if (fd <= 0)
		return (NULL);
	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (NULL);
		buffer[bytes_read] = '\0';
		buffer_rest = ft_strjoin_free(buffer_rest, buffer);
		if (ft_strchr(buffer, '\n'))
		{
			temp = line_before_n(buffer_rest);
			break ;
		}
	}
	buffer_rest = line_after_n(buffer_rest);
	free(buffer);
	return (temp);
}
// valgrind --vgdb-error=0 --show-leak-kinds=all --leak-check=full ./a.out
// gdb -tui ./a.out
