#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char	*hundel_quotes(char c, char **s)
{
	char	*rtn;
	int		i;
	char	*start;

	rtn = *s + 1;
	i = 0;
	while (start[i] != c && start[i])
		i++;
	rtn = malloc(i + 1);
	if (!rtn)
		return (NULL);
	i = 0;
	while (start[i] != c && start[i])
	{
		rtn[i] = start[i];
		i++;
	}
	rtn[i] = '\0';
	*s = start + i + 1;
	return (rtn);
}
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

char	*normilize(char *s)
{
	int		i;
	int		len;
	char	c;
	char	*pe;
	char	*rtn;

	i = 0;
	pe = s + ft_strlen(s);
	len = check(s, pe);
	if (len == -1)
	{
		printf("quotes not balanced\n");
		return (0);
		;
	}
	rtn = malloc(len * sizeof(char));
	while (s < pe)
	{
		c = *s;
		if (c == '\'' || c == '\"')
		{
			s++;
			while (s < pe && *s != c)
			{
				rtn[i++] = *s;
				s++;
			}
			if (*s != c)
			{
				free(rtn);
				return (0);
			}
		}
		s++;
	}
	return (rtn);
}

int	main(void)
{
	printf("[%s]\n", normilize("\"  ls\""));
	return (0);
}