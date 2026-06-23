/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashkoza <ashkoza@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 10:54:26 by ashkoza           #+#    #+#             */
/*   Updated: 2025/12/17 17:28:56 by ashkoza          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# define SEPARATOR '\n'
# include <stdlib.h>
# include <unistd.h>
# include <stddef.h>

typedef struct s_chunks_left
{
	char	*buffer;
	ssize_t	size;
}	t_chunks_left;

char	*get_next_line(int fd);
void	cleanup_buffer(t_chunks_left *left);
int		has_new_line(char *buffer, ssize_t bytes_read);
void	handle_malloc_failure(t_chunks_left *left);
void	buffer_to_chunks(ssize_t start, ssize_t size, char *buffer,
			char *chunks);
void	string_append(t_chunks_left *left, char *buffer, ssize_t size);
int		read_line(int fd, t_chunks_left *left);
void	shift_leftovers(t_chunks_left *left, int start);
char	*extract_line(t_chunks_left *left);

#endif
