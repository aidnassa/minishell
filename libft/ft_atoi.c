/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/26 18:30:34 by aidnassa          #+#    #+#             */
/*   Updated: 2024/12/01 19:58:57 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../header.h"

int	ft_atoi(char *str)
{
	unsigned long	long_max;
	unsigned long	rtn;
	int				sgn;

	long_max = 9223372036854775807;
	rtn = 0;
	sgn = 1;
	while ((*str >= 9 && *str <= 13) || *str == 32)
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sgn = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		if (((*str - '0') + (rtn * 10)) > long_max && sgn == 1)
			return (-1);
		else if (((*str - '0') + (rtn * 10)) > long_max && sgn == -1)
			return (0);
		rtn = (*str - '0') + (rtn * 10);
		str++;
	}
	return (sgn * rtn);
}
