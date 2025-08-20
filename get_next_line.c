/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: armeneze <armeneze@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 09:08:14 by armeneze          #+#    #+#             */
/*   Updated: 2025/08/20 10:11:49 by armeneze         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	char	*buffer;
	int		buffer_size;

	buffer_size = BUFFER_SIZE;
	buffer = (char *)malloc(sizeof(char) * (buffer_size + 1));

	read(fd, buffer, buffer_size);
	return (buffer);
}
