#include "../header.h"

int	envcmd(t_env *env)
{
    if (!env)
        return (0);
	env = env->next;
	while (env)
	{
		if (env->name && env->value)
		{
			ft_putstr_fd(env->name, 1);
			ft_putstr_fd("=", 1);
			ft_putstr_fd(env->value, 1);
			ft_putstr_fd("\n", 1);
		}
		env = env->next;
	}
	return (0);
}