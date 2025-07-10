#include "../header.h"

void	skip_whitespace(char **s, char *pe)
{
	while (*s < pe && ft_strchr(whitespaces, **s))
		(*s)++;
}