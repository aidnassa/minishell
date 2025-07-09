/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/27 14:10:33 by aidnassa          #+#    #+#             */
/*   Updated: 2024/10/27 15:13:46 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

static size_t  ft_strlcpy(char *dst, char *src, size_t dstsize)
{
        size_t  i;
        size_t  srclen;

        i = 0;
        srclen = ft_strlen(src);
        if (dstsize == 0)
                return (srclen);
        while (i < dstsize - 1 && src[i])
        {
                dst[i] = src[i];
                i++;
        }
        dst[i] = '\0';
        return (srclen);
}
char	*ft_strdup(char *s1)
{
	size_t	n;
	char	*s2;

	n = ft_strlen(s1) + 1;
	s2 = malloc(n);
	if (!s2)
		return (NULL);
	ft_strlcpy(s2, s1, n);
	return (s2);
}
