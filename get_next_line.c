/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yabouayy <yabouayy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                + +#+#+#+#+#+ +#+           */
/*   Created: 2026/11/26 12:50:50 by yabouayy          #+#    #+#             */
/*   Updated: 2026/11/26 12:50:50 by yabouayy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include "get_next_line_bonus.h"

static char	*read_until_newline(char *line, int fd)
{
	char	*buf;
	ssize_t	bytes_read;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (free(line), NULL);
	bytes_read = 1;
	while (!has_new_line(line) && bytes_read > 0)
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free(buf), free(line), NULL);
		buf[bytes_read] = '\0';
		line = ft_strjoin_free(line, buf);
		if (!line)
			return (free(buf), NULL);
	}
	free(buf);
	if (!*line)
		return (free(line), NULL);
	return (line);
}

static char	*extract_line(t_fd *file)
{
	char	*line;
	char	*rest;
	size_t	i;

	i = find_new_line(file->line);
	line = ft_substr(file->line, 0, i);
	rest = ft_substr(file->line, i, ft_strlen(file->line) - i);
	free(file->line);
	file->line = rest;
	if (!line || !rest)
	{
		free(line);
		free(rest);
		file->line = NULL;
		return (NULL);
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static t_fd	*list;
	t_fd		*node;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	node = find_fd(&list, fd);
	if (!node)
		return (NULL);
	line = NULL;
	node->line = read_until_newline(node->line, fd);
	if (node->line)
		line = extract_line(node);
	if (!node->line || !*node->line)
		remove_fd(&list, node);
	return (line);
}
