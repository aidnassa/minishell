#include "../header.h"

char	*ft_strdupv2(char *p, char *pe)
{
	size_t	n;
	char	*s;

	n = (pe - p) + 1;
	s = malloc(n);
	if (!s)
		return (NULL);
	strlcpy(s, p, n);
	return (s);
}