/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 20:38:15 by aidnassa          #+#    #+#             */
/*   Updated: 2024/12/12 20:57:50 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*read_line(int fd, char **left, char *line)
{
	char	buf[BUFFER_SIZE + 1];
	int		n;

	while (1)
	{
		n = read(fd, buf, BUFFER_SIZE);
		if (n < 0)
			return (ft_free(&line));
		buf[n] = '\0';
		line = build_line(line, buf, *left, n);
		if (!line)
			break ;
		if (ft_strchrv3(line, '\n'))
		{
			line = ft_splitv3(line, left);
			break ;
		}
		if (n < BUFFER_SIZE)
			break ;
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*left;
	char		*line;

	line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (left != NULL)
	{
		line = ft_strdupv3(left);
		ft_free(&left);
	}
	line = read_line(fd, &left, line);
	return (line);
}
