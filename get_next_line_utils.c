/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashkoza <ashkoza@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 03:07:02 by ashkoza           #+#    #+#             */
/*   Updated: 2025/12/17 17:28:25 by ashkoza          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	buffer_to_chunks(ssize_t start, ssize_t size, char *buffer
		, char *chunks)
{
	int	i;

	i = 0;
	while (i < size)
	{
		chunks[start + i] = buffer[i];
		++i;
	}
	chunks[start + i] = '\0';
}

void	handle_malloc_failure(t_chunks_left *left)
{
	if (left->buffer)
	{
		free(left->buffer);
		left->buffer = NULL;
		left->size = 0;
	}
}

int	has_new_line(char *buffer, ssize_t bytes_read)
{
	ssize_t	i;

	i = 0;
	while (i < bytes_read)
	{
		if (buffer[i] == SEPARATOR)
			return (1);
		++i;
	}
	return (0);
}

void	cleanup_buffer(t_chunks_left *left)
{
	if (left->buffer)
	{
		free(left->buffer);
		left->buffer = NULL;
		left->size = 0;
	}
}
