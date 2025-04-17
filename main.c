#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>

#define whitespace "\t\v\n\r "

typedef struct	s_execcmd
{
	int	type;
	char *argv;
	char *eargv;
} t_execcmd;

int	peek(char **ps, char *es, char *tokn)
{
	char *s;

	s = *ps;
	while (s < es && strchr(whitespace, *s))
		s++;
	*ps = s;
	return (*s && strchr(tokn, *s));
}

size_t	ft_strlen(char *s)
{
	size_t len;

	len = 0;
	while (*(s++))
		len++;
	return (len);
}

int	gettoken(char **ps, char *pe, char **start, char **end)
{
	int	r;
	char *s;

	s = *ps;
	while (s < pe && strchr(whitespace, *s))
		s++;
	if (start)
		*start = s;
	r = *s;
	if (r == '\0')
		r = 0;
	else if (r == '|')
		s++;
	else if (r == '<')
	{
		s++;
		if (*s == '<')
		{
			r = '-';
			s++;
		}
	}
	else if (r == '>')
	{
		s++;
		if (*s == '>')
		{
			r = '+';
			s++;
		}
	}
	else
	{
		r = 'x';
		while (s < pe && !strchr("<|>", *s))
				s++;
	}
	if (end)
		*end = s;
	while (s < pe && strchr(whitespace, *s))
		s++;
	*ps = s;
	return (r);
}

void buildexeccmd(char *start, char *end)
{
	while (start < end)
	{
		write(1, start, 1);
		start++;
	}
	write(1, "\n", 1);
}


void	parseline(char *s)
{
	char *pe;
	char *start;
	char *end;

	pe = s + ft_strlen(s);
	while (s < pe)
	{
		int t = gettoken(&s, pe, &start, &end);
		if (t == 0)
			break;
		if (t == 'x')
			buildexeccmd(start, end);
		else if (t == '|')
			buildexeccmd(start, end);
		else if (t == '<' || t == '>' || t == '+' || t == '-')
			buildexeccmd(start, end);
		else
		{
			printf("syntax error");
			break ;
		}
	}
}

int	main(void)
{
	char *s;

	while (1)
	{
		s = readline("$ ");
		if (s[0] != 0)
			parseline(s);
		free(s);
	}
	return (0);
}
