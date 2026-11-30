/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yabouayy <yabouayy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                + +#+#+#+#+#+ +#+           */
/*   Created: 2026/11/26 12:50:50 by yabouayy          #+#    #+#             */
/*   Updated: 2026/11/30 10:55:12 by yabouayy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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

char	*get_next_line(int fd)
{
	static char	*ret_line;
	char		*line;
	char		*temp;
	size_t		i;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	ret_line = read_until_newline(ret_line, fd);
	if (!ret_line)
		return (NULL);
	i = find_new_line(ret_line);
	if (!i)
		i = ft_strlen(ret_line);
	line = ft_substr(ret_line, 0, i);
	temp = ft_substr(ret_line, i, ft_strlen(ret_line) - i);
	free(ret_line);
	ret_line = temp;
	if (!temp)
		return (free(line), NULL);
	if (!line || !*temp)
	{
		free(ret_line);
		ret_line = NULL;
	}
	return (line);
}
