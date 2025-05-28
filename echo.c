/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 22:51:36 by aidnassa          #+#    #+#             */
/*   Updated: 2025/05/08 22:51:37 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

static int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	unsigned char	c1;
	unsigned char	c2;

	while (n-- > 0)
	{
		c1 = (unsigned char) *s1++;
		c2 = (unsigned char) *s2++;
		if (c1 != c2)
			return (c1 - c2);
		if (!c1 || !c2)
			return (0);
	}
	return (0);
}

static size_t	ft_strlen(char *str)
{
	size_t	len;

	len = 0;
	while (*(str++) != '\0')
		len++;
	return (len);
}

int	isnflag(char *argv)
{

	if (ft_strncmp(argv, "-n", 2))
		return (0);
	argv += 2;
	while (*argv && *argv == 'n')
		argv++;
	if (*argv != '\0')
		return (0);
	return (1);
}
static int	argvlen(char *argv[])
{
	int	len;

	len = 0;
	if (!argv)
		return (0);
	while (argv[len])
		len++;
	return (len);
}

int	echocmd(char *argv[])
{
	int n;
	int	argc;
	int	nflag;

	n = 0;
	nflag = 1;
	argc = argvlen(argv);
	while (nflag && *++argv)
	{
		nflag = isnflag(*argv);
		n++;
	}
	while (*argv)
	{
		write(1, *argv, ft_strlen(*argv));
		argv++;
		if (*argv)
			write(1, " ", 1);
	}
	if (n == 1 && !nflag)
		write(1, "\n", 1);
	return (0);
}
