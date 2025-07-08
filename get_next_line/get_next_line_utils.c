/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 20:38:15 by aidnassa          #+#    #+#             */
/*   Updated: 2025/01/30 23:45:29 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_free(char **str)
{
	free(*str);
	*str = NULL;
	return (NULL);
}

char	*ft_strchrv3(char *s, int c)
{
	while (s && *s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (NULL);
}

char	*ft_strdupv3(char *s1)
{
	int		n;
	char	*s2;

	if (!s1)
		return (NULL);
	n = 0;
	while (s1[n])
		n++;
	if (!n)
		return (NULL);
	s2 = malloc(n + 1);
	if (!s2)
		return (NULL);
	s2[n] = '\0';
	while (n--)
		s2[n] = s1[n];
	return (s2);
}

char	*ft_splitv3(char *line, char **left)
{
	char	*nl;
	char	*rtn;
	int		i;

	nl = ft_strchrv3(line, '\n');
	if (nl)
	{
		i = nl - line;
		free(*left);
		*left = ft_strdupv3(nl + 1);
		rtn = malloc(i + 2);
		if (!rtn)
		{
			ft_free(left);
			ft_free(&line);
			return (NULL);
		}
		rtn[i] = '\n';
		rtn[i + 1] = '\0';
		while (i--)
			rtn[i] = line[i];
		free(line);
		return (rtn);
	}
	return (line);
}

char	*build_line(char *last, char *buf, char *left, int n)
{
	int		j;
	int		k;
	char	*line;

	j = 0;
	k = 0;
	while (last && last[j])
		j++;
	while (left && left[k])
		k++;
	if (!(j + k + n))
		return (ft_free(&last));
	line = malloc(n + j + k + 1);
	if (!line)
		return (ft_free(&last));
	line[n + j + k] = '\0';
	while (n--)
		line[j + k + n] = buf[n];
	while (j--)
		line[j + k] = last[j];
	while (k--)
		line[k] = left[k];
	free(last);
	return (line);
}
