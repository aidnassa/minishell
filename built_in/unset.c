#include "../header.h"

int	_unsetenv(t_env **env, char *argv[])
{
	int	i;
	int	err;

	i = 0;
	err = 0;
	while (argv[++i])
	{
		if (!validname(argv[i]))
		{
			err = 1;
			ft_putstr_fd("unset: `", 2);
			ft_putstr_fd(argv[i], 2);
			ft_putstr_fd("' not a valid identifier\n", 2);
			continue ;
		}
		delenv(env, argv[i]);
	}
	return (err);
}

int	unsetcmd(t_env **env, char *argv[])
{
	int	argc;

	argc = argvlen(argv);
	if (argc > 1)
		return (_unsetenv(env, argv));
	return (0);
}