/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yabouayy <yabouayy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                + +#+#+#+#+#+ +#+           */
/*   Created: 2026/11/29 14:22:31 by yabouayy          #+#    #+#             */
/*   Updated: 2026/11/29 14:22:31 by yabouayy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

#include_next "get_next_line.h"

typedef struct s_fd
{
	int			fd;
	char		*line;
	struct s_fd	*next;
}	t_fd;

void	remove_fd(t_fd **list, t_fd *node);
t_fd	*find_fd(t_fd **list, int fd);

#endif