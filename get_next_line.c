/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: armeneze <armeneze@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 09:08:14 by armeneze          #+#    #+#             */
/*   Updated: 2025/08/30 11:11:25 by armeneze         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

#include <stdio.h>

char	*ft_strchr(const char *s, int c)
{
	int		count;
	char	*string;

	count = 0;
	string = (char *)s;
	while (string[count] != '\0')
	{
		if (string[count] == (char)c)
		{
			return (string + count);
		}
		count ++;
	}
	if (c == '\0')
	{
		return (&string[count]);
	}
	return (0);
}

size_t	ft_strlen(const char *string)
{
	size_t	count;

	count = 0;
	while (string[count] != '\0')
	{
		count ++;
	}
	return (count);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*result;
	size_t	len_s1;
	size_t	len_s2;
	int		count;

	len_s1 = ft_strlen((char *)s1);
	len_s2 = ft_strlen((char *)s2);

	result = malloc(len_s1 + len_s2 + 1);
	count = 0;
	while (s1[count] != '\0')
	{
		result[count] = s1[count];
		count ++;
	}
	count = 0;
	while (s2[count] != '\0')
	{
		result[count + len_s1] = s2[count];
		count ++;
	}
	result[count + len_s1] = '\0';
	return (result);
}

char	*read_line_file(int fd, char buffer_rest)
{
	char	*buffer_read;
	ssize_t	bytes_read;
	char	*result;

	buffer_read = malloc(BUFFER_SIZE);

	bytes_read = 1;
	result = "";
	while (!ft_strchr(buffer_read, '\n'))
	{
		bytes_read = (fd, buffer_read, BUFFER_SIZE);
		if (bytes_read == 0 && result == "")
			return (NULL);
		result = ft_strjoin(result, buffer_read);
	}
	return (result);
}


char	*get_next_line(int fd)
{
	static char	buffer_rest;

	if (fd <= 0)
		return (NULL);
	return (read_line_file(fd, buffer_rest));
}
