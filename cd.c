/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 22:51:54 by aidnassa          #+#    #+#             */
/*   Updated: 2025/05/08 22:51:55 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

int	main(int argc, char *argv[])
{
	(void) argc;
	(void) argv;
	char	aa[100];

	chdir(argv[1]);
	char *a = getcwd(aa, 100);
	printf("cwd: [%s]\n", a);
	char *arg[] = {"/bin/ls", "-lha", NULL};
	execve("/bin/ls", arg, 0);
	return (0);
}
