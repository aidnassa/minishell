/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/29 16:33:19 by aidnassa          #+#    #+#             */
/*   Updated: 2024/11/13 23:37:06 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../header.h"

static int	get_size(long n)
{
	int		size;

	size = 0;
	if (n <= 0)
	{
		n = n * -1;
		size++;
	}
	while (n > 0)
	{
		size++;
		n = n / 10;
	}
	return (size);
}

char	*ft_itoa(int nn)
{
	char	*str;
	int		size;
	long	n;

	n = (long)nn;
	size = get_size(n);
	str = malloc((size + 1) * sizeof(char));
	if (!str)
		return (NULL);
	str[size] = '\0';
	if (n < 0)
	{
		n *= -1;
		str[0] = '-';
	}
	if (n == 0)
		str[0] = '0';
	while (size-- && n != 0)
	{
		str[size] = (n % 10) + '0';
		n = n / 10;
	}
	return (str);
}
