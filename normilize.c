#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int check(char *s, char *pe)
{
	char c;
	int i;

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

char *normilize(char *p, char *pe)
{
	int i;
	int	len;
	char c;
	char *s;

	i = 0;

	if (!p)
		return (0);
	len = check(p, pe);
	if 	(len == -1)
	{
		printf("quotes not balanced\n");
		return (0);;
	}
	s = malloc((len + 1) * sizeof(char ));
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
