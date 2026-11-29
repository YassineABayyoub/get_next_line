/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yabouayy <yabouayy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                + +#+#+#+#+#+ +#+           */
/*   Created: 2026/11/29 14:20:59 by yabouayy          #+#    #+#             */
/*   Updated: 2026/11/29 14:20:59 by yabouayy         ###   ########.fr       */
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
