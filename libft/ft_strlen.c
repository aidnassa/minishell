#include "../header.h"

size_t	ft_strlen(char *str)
{
	size_t	len;

	len = 0;
    if (!str)
        return (len);
	while (str[len] != '\0')
		len++;
	return (len);
}