/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 22:51:54 by aidnassa          #+#    #+#             */
/*   Updated: 2025/05/10 22:36:47 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

size_t	ft_strlen(char *str)
{
	int	len;

	len = 0;
	while (*(str++) != '\0')
		len++;
	return (len);
}

void	error(char *path)
{
	write(2, "cd: ", 4);
	write(2, path, ft_strlen(path));
	write(2, ": No such file or directory\n", 28);
}
int	main(int argc, char *argv[])
{
	int err;

	if (argc == 1)
		err = chdir(getenv("HOME"));
	else
		err = chdir(argv[1]);
	if (err)
	{
		error(argv[1]);
		return (1);	
	}
	return (0);
}
