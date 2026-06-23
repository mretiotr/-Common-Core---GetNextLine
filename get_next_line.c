/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashkoza <ashkoza@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 01:20:56 by ashkoza           #+#    #+#             */
/*   Updated: 2025/12/17 17:28:45 by ashkoza          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	string_append(t_chunks_left *left, char *buffer, ssize_t size)
{
	char	*new_chunks;

	new_chunks = NULL;
	if (!left->buffer)
	{
		new_chunks = malloc(size + 1);
		if (!new_chunks)
			return ;
		buffer_to_chunks(0, size, buffer, new_chunks);
		left->buffer = new_chunks;
		left->size = size;
		return ;
	}
	new_chunks = malloc(left->size + size + 1);
	if (!new_chunks)
	{
		handle_malloc_failure(left);
		return ;
	}
	buffer_to_chunks(0, left->size, left->buffer, new_chunks);
	buffer_to_chunks(left->size, size, buffer, new_chunks);
	free(left->buffer);
	left->buffer = new_chunks;
	left->size += size;
}

int	read_line(int fd, t_chunks_left *left)
{
	ssize_t	bytes_read;
	char	*buffer;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (1);
	while (1)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(buffer);
			return (1);
		}
		if (bytes_read == 0)
			break ;
		string_append(left, buffer, bytes_read);
		if (has_new_line(buffer, bytes_read))
			break ;
	}
	free(buffer);
	return (0);
}

void	shift_leftovers(t_chunks_left *left, int start)
{
	int	i;

	i = 0;
	while (start + i < left->size)
	{
		left->buffer[i] = left->buffer[start + i];
		++i;
	}
	left->buffer[i] = '\0';
	left->size = i;
	if (left->size == 0)
	{
		free(left->buffer);
		left->buffer = NULL;
	}
}

char	*extract_line(t_chunks_left *left)
{
	char	*line;
	int		size;
	int		i;

	i = 0;
	size = 0;
	while (left->buffer[size] != SEPARATOR && left->buffer[size] != '\0')
		++size;
	if (left->buffer[size] == SEPARATOR)
		++size;
	line = malloc(sizeof(char) * (size + 1));
	if (!line)
		return (NULL);
	while (i < size)
	{
		line[i] = left->buffer[i];
		++i;
	}
	line[i] = '\0';
	shift_leftovers(left, size);
	return (line);
}

char	*get_next_line(int fd)
{
	char					*line;
	static t_chunks_left	left;

	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	if (!left.buffer || !has_new_line(left.buffer, left.size))
	{
		if (read_line(fd, &left) == 1)
		{
			cleanup_buffer(&left);
			return (NULL);
		}
	}
	if (!left.buffer || left.size == 0)
	{
		cleanup_buffer(&left);
		return (NULL);
	}
	line = extract_line(&left);
	return (line);
}
