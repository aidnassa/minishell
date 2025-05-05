/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 15:15:28 by aqrafi            #+#    #+#             */
/*   Updated: 2025/05/02 22:38:06 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

static int	count_word(char *s, char c)
{
	int		i;
	int		cont;

	i = 0;
	cont = 0;
	while (s[i] != '\0')
	{
		while (s[i] == c)
			i++;
		if (s[i] && s[i] != c)
			cont++;
		while (s[i] != c && s[i])
			i++;
	}
	return (cont);
}

char	**freeall(char **str, int j)
{
	int	i;

	i = 0;
	while (i < j)
	{
		free(str[i]);
		i++;
	}
	free(str);
	return (NULL);
}

char	*creat_s(char **s, char c)
{
	char	*str;
	int		i;
	char	*start;
	char	ch;
	int flg;
	int	j;

	start = *s;
	i = 0;
	j = 0;
	flg = 0;
	while (start[i] && start[i] != c)
		i++;
	str = malloc(i + 1);
	if (!str)
		return (NULL);
	i = 0;
	while (start[i] && start[i] != c)
	{
		if (start[i] == ch && flg == 1)
		{	
			
			flg = 0;
			i++;
		}
		if ((start[i] == '\'' || start[i] == '\"' ) && flg == 0)
		{
			ch = start[i++];
			flg = 1;
		}
		if (start[i] && start[i] != ch && start[i] != c)
		{
			str[j] = start[i];
			j++;
			i++;
		}
	}
	str[j] = '\0';
	*s = *s + i;
	return (str);
}


char	**alloc_s(char *s, char c, int cnt)
{
	char	**str;
	int		len;
	int		j;

	j = 0;
	str = (char **)malloc(sizeof(char *) * (cnt + 1));
	if (!str)
		return (NULL);
	while (j < cnt)
	{
		len = 0;
		while (*s == c)
			s++;
		str[j] = creat_s(&s, c);
		if (!str[j])
			return (freeall(str, j));
		j++;
	}
	str[cnt] = NULL;
	return (str);
}

char	**ft_split(char *s, char c)
{
	char **str;
	int cnt;
	int j;

	if (!s)
		return (NULL);
	j = 0;
	cnt = count_word(s, c);
	str = alloc_s(s, c, cnt);
	if (!str)
		return (NULL);
	return (str);
}