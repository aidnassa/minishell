/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 15:02:16 by aidnassa          #+#    #+#             */
/*   Updated: 2024/11/13 21:14:06 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../header.h"

void	*ft_memset(void *b, int c, size_t len)
{
	unsigned char	*s;

	s = (unsigned char *)b;
	while (len--)
		*s++ = (unsigned char)c;
	return (b);
}
