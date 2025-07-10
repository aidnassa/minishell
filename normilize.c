/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normilize.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:34:48 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 21:34:49 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

int	check(char *s, char *pe)
{
	char	c;
	int		i;

	i = 0;
	while (s < pe)
	{
		c = *s;
		if (c == '\'' || c == '\"')
		{
			s++;
			while (s < pe && *s != c)
			{
				s++;
				i++;
			}
			if (*s != c)
				return (-1);
		}
		if (*s != '\'' && *s != '\"')
			i++;
		s++;
	}
	return (i);
}

char	*normilize(char *p, char *pe)
{
	int		i;
	int		len;
	char	c;
	char	*s;

	i = 0;
	if (!p)
		return (0);
	len = check(p, pe);
	if (len == -1)
	{
		ft_putstr_fd("quotes not balanced\n", 2);
		return (0);
	}
	s = malloc((len + 1) * sizeof(char));
	s[len] = 0;
	while (p < pe)
	{
		c = *p;
		if (c == '\'' || c == '\"')
		{
			p++;
			while (p < pe && *p != c)
			{
				s[i++] = *p;
				p++;
			}
			if (*p != c)
			{
				free(s);
				return (0);
			}
		}
		if (*p != '\'' && *p != '\"')
			s[i++] = *p;
		p++;
	}
	return (s);
}
