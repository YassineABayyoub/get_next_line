/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yabouayy <yabouayy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                + +#+#+#+#+#+ +#+           */
/*   Created: 2026/11/29 14:20:59 by yabouayy          #+#    #+#             */
/*   Updated: 2026/11/30 10:55:15 by yabouayy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

t_fd	*find_fd(t_fd **list, int fd)
{
	t_fd	*node;

	node = *list;
	while (node && node->fd != fd)
		node = node->next;
	if (node)
		return (node);
	node = malloc(sizeof(t_fd));
	if (!node)
		return (NULL);
	node->fd = fd;
	node->line = NULL;
	node->next = *list;
	*list = node;
	return (node);
}

void	remove_fd(t_fd **list, t_fd *node)
{
	while (*list && *list != node)
		list = &(*list)->next;
	if (!*list)
		return ;
	*list = node->next;
	free(node->line);
	free(node);
}

static char	*read_until_newline(char *line, int fd)
{
	char	*buf;
	ssize_t	bytes_read;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (free(line), NULL);
	bytes_read = 1;
	while (!find_new_line(line) && bytes_read > 0)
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
