/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 20:28:57 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 22:20:21 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

char	*skip_whitespaces(char *str)
{
	while (*str && ft_strchr(WHITESPACES, *str))
		str++;
	return (str);
}
