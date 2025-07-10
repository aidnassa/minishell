/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdupv2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 21:54:57 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 21:55:13 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
