/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 16:14:22 by aidnassa          #+#    #+#             */
/*   Updated: 2024/12/12 21:01:47 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 5
# endif

char	*get_next_line(int fd);
char	*read_line(int fd, char **left, char *line);
char	*build_line(char *last, char *buf, char *left, int n);
char	*ft_splitv3(char *line, char **left);
char	*ft_strdupv3(char *s1);
char	*ft_strchrv3(char *s, int c);
char	*ft_free(char **str);

#endif
