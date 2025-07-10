/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environ.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aqrafi <aqrafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/11 13:27:10 by aidnassa          #+#    #+#             */
/*   Updated: 2025/07/05 22:47:28 by aqrafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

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
	char	**nv;
	t_env	*new;

	i = -1;
	new = NULL;
	if (!envp)
		return (0);
	appendenv(&new, newenv(ft_strdup("?"), ft_strdup("0")));
	while (envp && envp[++i])
	{
		nv = ft_splitv2(envp[i], '=');
		if (nv && nv[0] && nv[1])
			appendenv(&new, newenv(ft_strdup(nv[0]), ft_strdup(nv[1])));
		free_arg(nv);
	}
	return (new);
}

int	envlen(t_env *env)
{
	int		len;
	t_env	*tmp;

	len = 0;
	if (!env)
		return (len);
	tmp = env->next;
	while (tmp)
	{
		len++;
		tmp = tmp->next;
	}
	return (len);
}

char	**env_to_arr(t_env *env)
{
	int		len;
	int		i;
	char	**arr;
	t_env	*tmp;

	if (!env)
		return (NULL);
	i = -1;
	len = envlen(env);
	tmp = env->next;
	;
	arr = malloc(sizeof(char *) * (len + 1));
	while (++i < len)
	{
		arr[i] = ft_strdup(tmp->name);
		if (tmp->value)
		{
			arr[i] = ft_strjoin(arr[i], ft_strdup("="));
			arr[i] = ft_strjoin(arr[i], ft_strdup(tmp->value));
		}
		tmp = tmp->next;
	}
	arr[len] = NULL;
	return (arr);
}
int	updateenv(t_env *env, char *name, char *value)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (!ft_strcmp(tmp->name, name))
		{
			free(tmp->value);
			tmp->value = value;
			return (0);
		}
		tmp = tmp->next;
	}
	appendenv(&env, newenv(ft_strdup(name), value));
	return (1);
}

// consist solely of uppercase letters, digits, and the '_' (underscore)
// name should not begin with a digit
int	validname(char *name)
{
	if (*name == '\0' || (!ft_isalpha(*name) && *name != '_'))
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
	if (ft_strlen(*name) > 1 && *name[0] == '$')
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
		if (ft_strcmp(env->name, name) == 0)
		{
			free(name);
			if (!env->value)
				return (NULL);
			return (ft_strdup(env->value));
		}
		env = env->next;
	}
	free(name);
	return (NULL);
}
char	yesno(char *tmp, char *se)
{
	char	c;

	c = '\0';
	while (tmp <= se)
	{
		c = *tmp;
		if (c == '"' || c == '\'')
		{
			tmp++;
			while (tmp <= se && *tmp != c)
				tmp++;
			if (*tmp != c)
				return (c);
		}
		tmp++;
	}
	return (c);
}

void	process_dollar_helper(t_env *env, t_ah *ah, char **tmp, char **str)
{
	if (*(ah->se) == '?')
	{
		(*tmp)++;
		*str = ft_strjoin(*str, getenvvalue(env, ft_strdup("?")));
	}
	else
	{
		if (!ah->heredoc)
			*str = ft_strjoin(*str, ft_strdup("\""));
		*str = ft_strjoin(*str, getenvvalue(env, ft_strdupv2(ah->se, ah->ee)));
		if (!ah->heredoc)
			*str = ft_strjoin(*str, ft_strdup("\""));
	}
}
void process_dollar(t_env *env, t_ah *ah, char **tmp, char **str)
{
	int		yes;
	char	*sse;

	ah->se = ft_strchr(*tmp, '$');
	*str = ft_strjoin(*str, ft_strdupv2(*tmp, ah->se));
	yes = yesno(ah->argv, ah->se);
	sse = ah->se;
	*tmp = ++(ah->se);
	if (*(ah->se) && (*(ah->se) >= '0' && *(ah->se) <= '9'))
	{
		(*tmp)++;
		return;
	}
	while (*tmp[0] && (ft_isalpha(*tmp[0]) || *tmp[0] == '_'))
		(*tmp)++;
	ah->ee = *tmp;
	if (ah->se == *tmp && (*tmp[0] == '\0'|| *tmp[0] == '$'))
		*str = ft_strjoin(*str, ft_strdup("$"));
	else if (!ah->heredoc && yes == '\'' && yes != '?')
		*str = ft_strjoin(*str, ft_strdupv2(sse, ah->ee));
	else
		process_dollar_helper(env, ah, tmp, str);
}

void	process_dollar_helper(t_env *env, t_ah *ah, char **tmp, char **str)
{
	if (*(ah->se) == '?')
	{
		(*tmp)++;
		*str = ft_strjoin(*str, getenvvalue(env, ft_strdup("?")));
	}
	else
	{
		if (!ah->heredoc)
			*str = ft_strjoin(*str, ft_strdup("\""));
		*str = ft_strjoin(*str, getenvvalue(env, ft_strdupv2(ah->se, ah->ee)));
		if (!ah->heredoc)
			*str = ft_strjoin(*str, ft_strdup("\""));
	}
}
void process_dollar(t_env *env, t_ah *ah, char **tmp, char **str)
{
	int		yes;
	char	*sse;

	ah->se = ft_strchr(*tmp, '$');
	*str = ft_strjoin(*str, ft_strdupv2(*tmp, ah->se));
	yes = yesno(ah->argv, ah->se);
	sse = ah->se;
	*tmp = ++(ah->se);
	if (*(ah->se) && (*(ah->se) >= '0' && *(ah->se) <= '9'))
	{
		(*tmp)++;
		return;
	}
	while (*tmp[0] && (ft_isalpha(*tmp[0]) || *tmp[0] == '_'))
		(*tmp)++;
	ah->ee = *tmp;
	if (ah->se == *tmp && (*tmp[0] == '\0'|| *tmp[0] == '$'))
		*str = ft_strjoin(*str, ft_strdup("$"));
	else if (!ah->heredoc && yes == '\'' && yes != '?')
		*str = ft_strjoin(*str, ft_strdupv2(sse, ah->ee));
	else
		process_dollar_helper(env, ah, tmp, str);
}

char	*expendenv(t_env *env, char *argv, int heredoc)
{
       char *tmp;
       char *str;
       char *se;
       char *sse;
       char *ee;

       if (!argv)
	   		return (argv);
		str = NULL;
	    if (*argv == 0)
               return (str);
       tmp = argv;
       while (*tmp)
       {
               se = ft_strchr(tmp, '$');
               if (se)
               {
                       str = ft_strjoin(str, ft_strdupv2(tmp, se));
                       char yes = yesno(argv, se);
                       sse = se;
                       tmp = ++se;
					   if (*se && *se >= '0' && *se <= '9')
					   {
							tmp++;
							continue;
					   }
                       while (*tmp && (ft_isalpha(*tmp) || *tmp == '_'))
						    tmp++;
                       ee = tmp;
					   if (se == tmp && (*tmp == '\0'|| *tmp == '$'))
							str = ft_strjoin(str, ft_strdup("$"));
					   else if (!heredoc && yes == '\'' && yes != '?')
					   		str = ft_strjoin(str, ft_strdupv2(sse, ee));
                       else
					   {
						if (*se == '?')
						{
							tmp++;
							str = ft_strjoin(str, getenvvalue(env, ft_strdup("?")));
						}
						else
						{
							if (!heredoc)
								str = ft_strjoin(str, ft_strdup("\""));
							str = ft_strjoin(str, getenvvalue(env, ft_strdupv2(se, ee)));
							if (!heredoc)
								str = ft_strjoin(str, ft_strdup("\""));
						}
					   }
               }
               else
               {
                       str = ft_strjoin(str, ft_strdup(tmp));
                       break;
               }
       }
       return (str);
}

// char   *expendenv(t_env *env, char *argv, int heredoc)
// {
//        char *tmp;
//        char *str;
//        char *se;
//        char *sse;
//        char *ee;
	   
// 	   str = NULL;
//        tmp = argv;
//        while (tmp && *tmp)
//        {
//                se = ft_strchr(tmp, '$');
//                if (se)
//                {
//                        str = ft_strjoin(str, ft_strdupv2(tmp, se));
//                        char yes = yesno(argv, se);
//                        sse = se;
//                        tmp = ++se;
// 					   if (*se && (*se >= '0' && *se <= '9'))
// 					   {
// 							tmp++;
// 							continue;
// 					   }
//                        while (*tmp && (ft_isalpha(*tmp) || *tmp == '_'))
// 						    tmp++;
//                        ee = tmp;
// 					   if (se == tmp && (*tmp == '\0'|| *tmp == '$'))
// 							str = ft_strjoin(str, ft_strdup("$"));
// 					   else if (!heredoc && yes == '\'' && yes != '?')
// 					   		str = ft_strjoin(str, ft_strdupv2(sse, ee));
//                        else
// 					   {
// 							if (*se == '?')
// 							{
// 								tmp++;
// 								str = ft_strjoin(str, getenvvalue(env, ft_strdup("?")));
// 							}
// 							else
// 							{
// 								if (!heredoc)
// 									str = ft_strjoin(str, ft_strdup("\""));
// 								str = ft_strjoin(str, getenvvalue(env, ft_strdupv2(se, ee)));
// 								if (!heredoc)
// 									str = ft_strjoin(str, ft_strdup("\""));
// 							}
// 						}
//                }
//                else
//                {
//                        str = ft_strjoin(str, ft_strdup(tmp));
//                        break;
//                }
//        }
//        return (str);
// }

void	addenv(t_env *env, char *name, char *value)
{
	t_env	*env2;

	env2 = env;
	while (env2)
	{
		if (ft_strcmp(env2->name, name) == 0)
		{
			free(name);
			if (!value)
				return ;
			free(env2->value);
			env2->value = value;
			return ;
		}
		env2 = env2->next;
	}
	env2 = env;
	while (env2->next)
		env2 = env2->next;
	env2->next = newenv(name, value);
}

void	err_ident(char *name, char *value, char *es)
{
	ft_putstr_fd("export: `", 2);
	ft_putstr_fd(name, 2);
	if (es)
	{
		ft_putstr_fd("=", 2);
		ft_putstr_fd(value, 2);
	}
	ft_putstr_fd("': not a valid identifier\n", 2);
	free(name);
}

int	_setenv(t_env *env, char *argv[])
{
	int		i;
	int		err;
	char	*name;
	char	*end;
	char	*value;

	i = 0;
	err = 0;
	while (argv[++i])
	{
		tokenenv(argv[i], &name, &end, &value);
		name = ft_strdupv2(name, end);
		if (!validname(name))
		{
			err = 1;
			err_ident(name, value, ft_strchr(argv[i], '='));
			continue ;
		}
		if (ft_strchr(argv[i], '='))
			value = ft_strdup(value);
		else
			value = NULL;
		addenv(env, name, value);
	}
	return (err);
}

void	delenv(t_env **env, char *name)
{
	t_env	*tmp;
	t_env	*next;
	t_env	*prev;

	tmp = *env;
	prev = tmp;
	while (tmp)
	{
		next = tmp->next;
		if (ft_strcmp(tmp->name, name) == 0)
		{
			if (tmp == prev)
			{
				*env = next;
				clean_env_node(tmp);
				break ;
			}
			prev->next = next;
			clean_env_node(tmp);
			break ;
		}
		prev = tmp;
		tmp = next;
	}
}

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

int	exportcmd(t_env *env, char *argv[])
{
	int	argc;

	argc = argvlen(argv);
	if (argc == 1)
		listenv(env);
	if (argc > 1)
		return (_setenv(env, argv));
	return (0);
}

int	unsetcmd(t_env **env, char *argv[])
{
	int	argc;

	argc = argvlen(argv);
	if (argc > 1)
		return (_unsetenv(env, argv));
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
