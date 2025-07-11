/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_error.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 17:25:46 by aqrafi            #+#    #+#             */
/*   Updated: 2025/07/10 17:46:11 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

char	*chek_file(char *path, char *p, char *ep)
{
	struct stat	st;

	if (stat(path, &st) == -1)
		return (ERRNOENT);
	else if (st.st_mode & S_IFDIR && p >= ep)
		return (ERRISDIR);
	else if (st.st_mode & S_IFMT && (st.st_mode & S_IWUSR
			|| st.st_mode & S_IRUSR) == 0 && p >= ep)
		return (ERRPERM);
	else if (st.st_mode & S_IFMT && (st.st_mode & S_IFDIR) == 0 && p < ep)
		return (ERRNODIR);
	return (NULL);
}

char	*file_error(char *path)
{
	char	*p;
	char	*ep;
	char	*out;

	p = path;
	if (!path)
		return (NULL);
	ep = p + ft_strlen(path);
	while (*p == '/')
		p++;
	while (1)
	{
		walkme(path, &p, ep);
		out = chek_file(path, p, ep);
		if (out || p == ep)
			break ;
	}
	if (out)
	{
		ft_putstr_fd(path, 2);
		ft_putstr_fd(out, 2);
		return (out);
	}
	return (NULL);
}

void	free_arg(char **str)
{
	int	i;

	i = -1;
	if (!str)
		return ;
	while (str[++i])
		free(str[i]);
	free(str);
}
