/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 22:51:25 by aidnassa          #+#    #+#             */
/*   Updated: 2025/05/08 22:51:27 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include <limits.h>

int main(void)
{
	int i;
	char path[PATH_MAX];

	i = 0;
	getcwd(path, PATH_MAX);
	while (path[i])
		write(1, &path[i++], 1);
	write(1, "\n", 1);
	return (0);
}
