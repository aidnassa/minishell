/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gettoken.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:57:14 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 22:20:21 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

static void	set_end_and_skip(char **end, char **s, char *pe)
{
	if (end)
		*end = *s;
	skip_whitespace(s, pe);
}

static void	handle_redirect_left(char **s, int *r)
{
	(*s)++;
	if (**s == '<')
	{
		*r = '-';
		(*s)++;
	}
}

static void	handle_redirect_right(char **s, int *r)
{
	(*s)++;
	if (**s == '>')
	{
		*r = '+';
		(*s)++;
	}
}

static int	handle_word(char **s, char *pe, int *r)
{
	int	c;

	*r = 'x';
	while (*s < pe && !ft_strchr("<|> ", **s))
	{
		c = **s;
		if (c == '\'' || c == '\"')
		{
			(*s)++;
			while (*s < pe && **s != c)
				(*s)++;
			if (**s != c)
			{
				ft_putstr_fd("quotes not balanced\n", 2);
				return (*r = -1, 0);
			}
		}
		(*s)++;
	}
	return (1);
}

int	gettoken(char **ps, char *pe, char **start, char **end)
{
	int		r;
	char	*s;

	s = *ps;
	while (s < pe && ft_strchr(WHITESPACES, *s))
		s++;
	if (start)
		*start = s;
	r = *s;
	if (r == '\0')
		return (r = 0, skip_whitespace(&s, pe), *ps = s, r);
	if (r == '|')
		return (s++, set_end_and_skip(end, &s, pe), *ps = s, r);
	if (r == '<')
		return (handle_redirect_left(&s, &r), set_end_and_skip(end, &s, pe),
			*ps = s, r);
	if (r == '>')
		return (handle_redirect_right(&s, &r), set_end_and_skip(end, &s, pe),
			*ps = s, r);
	return (handle_word(&s, pe, &r), set_end_and_skip(end, &s, pe), *ps = s, r);
}
