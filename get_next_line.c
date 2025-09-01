/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: armeneze <armeneze@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 09:08:14 by armeneze          #+#    #+#             */
/*   Updated: 2025/09/01 14:42:29 by armeneze         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

#include <stdio.h>

char	*line_after_n(char *string)
{
	int		count;
	int		i;
	int		local_n;
	char	*result;

	count = 0;
	while (string[count] != '\0')
	{
		if (string[count] == '\n')
			local_n = count;
		count ++;
	}
	result = malloc(count - local_n * sizeof(char) - 1);
	i = 0;
	while (string[i + local_n + 1] != '\0')
	{
		result[i] = string[i + local_n + 1];
		i ++;
	}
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

char	*test_if_yes_return_n_else_0(char *string, char *buffer_rest)
{
	int		count;
	char	*result;

	count = 0;
	while (string[count] != '\0')
	{
		if (string[count] == '\n')
		{
			result = line_before_n(string);
			buffer_rest = line_after_n(string);
			return (result);
		}
		count ++;
	}
	return (result);
}

char	*read_line_file(int fd, char *buffer_rest, char *result)
{

}

char	*get_next_line(int fd)
{
	static char	*buffer_rest;
	char		*result;

	if (fd <= 0)
		return (NULL);
	return (read_line_file(fd, buffer_rest, result));
}
