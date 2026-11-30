/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yabouayy <yabouayy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                + +#+#+#+#+#+ +#+           */
/*   Created: 2026/11/29 14:22:31 by yabouayy          #+#    #+#             */
/*   Updated: 2026/11/30 10:55:16 by yabouayy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

typedef struct s_fd
{
	int			fd;
	char		*line;
	struct s_fd	*next;
}	t_fd;

char	*get_next_line(int fd);
size_t	ft_strlen(const char *s);
size_t	find_new_line(const char *s);
char	*ft_strjoin_free(char *s1, const char *s2);
char	*ft_substr(const char *s, size_t start, size_t len);

void	remove_fd(t_fd **list, t_fd *node);
t_fd	*find_fd(t_fd **list, int fd);

#endif
