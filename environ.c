/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environ.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aidnassa <aidnassa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/11 13:27:10 by aidnassa          #+#    #+#             */
/*   Updated: 2025/06/22 10:58:31 by aidnassa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

static char	*ft_strdup(char *p, char *pe)
{
	size_t	n;
	char	*s;

	n = (pe - p) + 1;
	s = malloc(n);
	if (!s)
		return (NULL);
	strlcpy(s, p, n);
	return (s);
}

static char	*ft_strjoin(char *s1, char *s2)
{
	char	*str;
	size_t	l_s1;
	size_t	l_s2;
	size_t	i;

	i = 0;
	if (!s1)
		s1 = strdup("");
	if (!s2)
		s2 = strdup("");
	l_s1 = strlen(s1);
	l_s2 = strlen(s2);
	str = malloc(l_s1 + l_s2 + 1);
	if (!str)
		return (NULL);
	while (*s1)
		str[i++] = (char)*s1++;
	while (*s2)
		str[l_s1++] = (char)*s2++;
	str[l_s1] = '\0';
	return (str);
}

t_env	*newenv(char *name, char *value)
{
	t_env	*env;

	env = malloc(sizeof(t_env));
	env->name = name;
	env->value = value;
	env->next = NULL;
	return (env);
}

void	listenv(t_env *env)
{
	env = env->next;
	while (env)
	{
		ft_putstr_fd("declare -x ", 1);
		ft_putstr_fd(env->name, 1);
		if (env->value)
		{
			ft_putstr_fd("=\"", 1);
			ft_putstr_fd(env->value, 1);
			ft_putstr_fd("\"", 1);
		}
		ft_putstr_fd("\n", 1);
		env = env->next;
	}
}

int	argvlen(char *argv[])
{
	int	len;

	len = 0;
	if (!argv)
		return (0);
	while (argv[len])
		len++;
	return (len);
}

// v2
int	tokenenv(char *envp, char **name, char **end, char **value)
{
	*name = envp;
	while (*envp && *envp != '=')
		envp++;
	*end = envp;
	if (*envp == '=')
		envp++;
	*value = envp;
	return (0);
}

void	appendenv(t_env **env, t_env *new)
{
	t_env	*tmp;

	if (!new)
		return ;
	tmp = *env;
	if (!tmp)
	{
		*env = new;
		return ;
	}
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

t_env	*preenv(char *envp[])
{
	int		i;
	char	*name;
	char	*end;
	char	*value;
	t_env	*new;

	i = 0;
	if (!envp)
		return (0);
	appendenv(&env, newenv(strdup("?"), strdup("0")));
	while (envp[i])
	{
		tokenenv(envp[i], &name, &end, &value);
		name = ft_strdup(name, end);
		value = ft_strdup(value, value + strlen(value));
		new = newenv(name, value);
		appendenv(&env, new);
		i++;
	}
	return (env);
}

int		env_len(t_env *env)
{
	int	len;

	len = 0;
	while (env)
	{
		len++;
		env = env->next;
	}
	return (len);
}
char	**env_to_arr(t_env *envv)
{
	int		len;
	int		i;
	char	**arr;
	t_env	*tmp;

	i = 0;
	tmp = envv;
	if (tmp)
		tmp = tmp->next;
	len = env_len(tmp);
	if (!len)
		return (NULL);
	arr = malloc(sizeof(char *) * len);
	while (tmp)
	{
		arr[i] = strdup(tmp->name);
		if (tmp->value)
		{
			arr[i] = ft_strjoin(arr[i], "=");
			arr[i] = ft_strjoin(arr[i], tmp->value);
		}
		tmp = tmp->next;
		i++;
	}
	return (arr);
}
int	updateenv(t_env *env, t_env *new, char *name, char *value)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (!strcmp(tmp->name, name))
		{
			free(tmp->value);
			tmp->value = value;
			return (0);
		}
		tmp = tmp->next;
	}
	tmp = new;
	while (tmp)
	{
		if (!strcmp(tmp->name, name))
		{
			free(tmp->value);
			tmp->value = value;
			return (0);
		}
		tmp = tmp->next;
	}
	return (1);
}

// consist solely of uppercase letters, digits, and the '_' (underscore)
// name should not begin with a digit
int	validname(char *name)
{
	if (*name == '\0' || (*name > '0' && *name <= '9'))
		return (0);
	while (*name && ((*name >= 'a' && *name <= 'z') || (*name >= 'A'
				&& *name <= 'Z') || (*name >= '0' && *name <= '9')
			|| *name == '_'))
	{
		name++;
		if (*name == '\0')
			return (1);
	}
	return (0);
}

// v2
int	tokendol(char **name, char **p, char **pe)
{
	int		f;
	char	c;

	f = 0;
	if (strlen(*name) > 1 && *name[0] == '$')
	{
		f = 1;
		*p = ++(*name);
	}
	else
		*p = (*name)++;
	while (*name[0] && *name[0] != ' ' && *name[0] != '$' && *name[0] != '=')
	{
		c = *name[0];
		(*name)++;
		if (c == '?')
			break ;
	}
	*pe = *name;
	return (f);
}

char	*getenvvalue(t_env *env, char *name)
{
	while (env)
	{
		if (strcmp(env->name, name) == 0)
		{
			free(name);
			if (!env->value)
				return (NULL);
			return (strdup(env->value));
		}
		env = env->next;
	}
	free(name);
	return (ft_strdup("", ""));
}
char yesno(char *tmp, char *se)
{
       char c;

       c = '\0';
       while (tmp <= se)
       {
               c = *tmp;
               if (c == '"' || c == '\'')
               {
                       tmp++;
                       while (tmp <= se && *tmp !=c )
                               tmp++;
                       if (*tmp != c)
                               return (c);
               }
               tmp++;
       }
       return (c);
}

char   *expendenv(t_env *env, char *argv)
{
       char *tmp;
       char *str;
       char *se;
       char *sse;
       char *ee;

       if (!argv || *argv == 0)
               return argv;
       tmp = argv;
       str = ft_strdup("", "");
	   char *tmp2 = tmp;
       while (*tmp)
       {
               se = strchr(tmp, '$');
               if (se)
               {
                       str = ft_strjoin(str, ft_strdup(tmp, se));
                       char yes = yesno(tmp2, se);
                       sse = se;
                       tmp = ++se;
                       while (*tmp && !strchr(" ?$'\"", *tmp))
						    tmp++;
                       ee = tmp;
					   if (yes == '\'' && yes != '?')
					   		str = ft_strjoin(str, ft_strdup(sse, ee));
                       else
					   {
						if (*se == '?')
						{
							tmp++;
							str = ft_strjoin(str, getenvvalue(env, strdup("?")));
						}
						else if (ee - se == 1)
							str = ft_strjoin(str, getenvvalue(env, ft_strdup(se, ee)));
						else
							str = ft_strjoin(str, getenvvalue(env, ft_strdup(se, ee)));
						}
               }
               else
               {
                       str = ft_strjoin(str, strdup(tmp));
                       break;
               }
       }
       return (str);
}
// char   *expendenv(t_env *env, char *argv)
// {
// 	(void) env;
// 	printf("argv: [%s]\n", argv);
// 	return (argv);
// }

void	addenv(t_env *env, t_env **tmp, char *name, char *value)
{
	t_env	*tmp2;
	t_env	*env2;

	tmp2 = *tmp;
	env2 = env;
	while (env2)
	{
		if (strcmp(env2->name, name) == 0)
		{
			if (!value) // if value is NULL, and the env already have a not NULL value; just return 
				return ;
			free(env2->value);
			env2->value = value;
			return ;
		}
		env2 = env2->next;
	}
	if (!*tmp)
	{
		*tmp = newenv(name, value);
		return ;
	}
	while (tmp2->next)
		tmp2 = tmp2->next;
	tmp2->next = newenv(name, value);
}

int	_setenv(char *argv[])
{
	int		i;
	int		err;
	char	*name;
	char	*end;
	char	*value;
	t_env	*tmp;

	i = 0;
	err = 0;
	tmp = NULL;
	while (argv[++i])
	{
		tokenenv(argv[i], &name, &end, &value);
		name = ft_strdup(name, end);
		if (!validname(name))
		{
			err = 1;
			ft_putstr_fd("export: `", 2);
			ft_putstr_fd(name, 2);
			ft_putstr_fd("=", 2);
			ft_putstr_fd(value, 2);
			ft_putstr_fd("': not a valid identifier\n", 2);
			free(name);
			continue ;
		}
		if (strchr(argv[i], '='))
			value = strdup(value);
		else
			value = NULL;
		addenv(env, &tmp, name, value);
	}
	appendenv(&env, tmp);
	return (err);
}

// you need to also free the name and value of the node
void	delenv(char *name, t_env **env)
{
	t_env	*tmp;
	t_env	*next;
	t_env	*prev;

	tmp = *env;
	prev = tmp;
	while (tmp)
	{
		next = tmp->next;
		if (strcmp(tmp->name, name) == 0)
		{
			if (tmp == prev)
			{
				*env = next;
				free(tmp);
				break ;
			}
			prev->next = next;
			free(tmp);
			break ;
		}
		prev = tmp;
		tmp = next;
	}
}

int	_unsetenv(char *argv[], t_env **env)
{
	int	i;
	int	err;

	i = 0;
	err = 0;
	while (argv[++i])
		argv[i] = expendenv(*env, argv[i]);
	i = 0;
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
		delenv(argv[i], env);
	}
	return (err);
}

int	exportcmd(char *argv[], t_env *env)
{
	int	argc;

	argc = argvlen(argv);
	if (argc == 1)
		listenv(env);
	if (argc > 1)
		return (_setenv(argv));
	return (0);
}

int	unsetcmd(char *argv[], t_env **env)
{
	int	argc;

	argc = argvlen(argv);
	if (argc > 1)
		return (_unsetenv(argv, env));
	return (0);
}

int	envcmd(t_env *env)
{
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
