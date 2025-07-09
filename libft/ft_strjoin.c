#include "../header.h"

char	*ft_strjoin(char *s1, char *s2)
{
	char	*str;
	size_t	len;
    size_t  v;
	size_t	i;

	i = -1;
	if (!s1)
		s1 = ft_strdup("");
	if (!s2)
		s2 = ft_strdup("");
	len = ft_strlen(s1) + ft_strlen(s2);
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	while (s1 && s1[++i])
		str[i] = s1[i];
    v = 0;
	while (s2 && s2[v])
		str[i++] = s2[v++];
	str[len] = '\0';
	free(s1);
	free(s2);
	return (str);
}