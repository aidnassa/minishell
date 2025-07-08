#include "header.h"
int nmb;

int	peek(char **ps, char *es, char *tokn)
{
	char	*s;
	
	s = *ps;
	while (s < es && strchr(whitespaces, *s))
		s++;
	*ps = s;
	return (*s && strchr(tokn, *s));
}

size_t	ft_strlen(char *s)
{
	size_t	len;

	len = 0;
	if (!s)
		return (0);
	while (*(s++))
		len++;
	return (len);
}

int	gettoken(char **ps, char *pe, char **start, char **end)
{
	int		r;
	int		c;
	char	*s;

	s = *ps;
	while (s < pe && strchr(whitespaces, *s))
		s++;
	if (start)
		*start = s;
	r = *s;
	if (r == '\0')
		r = 0;
	else if (r == '|')
		s++;
	else if (r == '<')
	{
		s++;
		if (*s == '<')
		{
			r = '-';
			s++;
		}
	}
	else if (r == '>')
	{
		s++;
		if (*s == '>')
		{
			r = '+';
			s++;
		}
	}
	else
	{
		r = 'x';
		while (s < pe && !strchr("<|> ", *s))
		{
			c = *s;
			if (c == '\'' || c == '\"')
			{
				s++;
				while (s < pe && *s != c)
					s++;
				if (*s != c)
				{
					printf("quotes not balanced\n");
					return (0);
				}
			}
			s++;
		}
	}
	if (end)
		*end = s;
	while (s < pe && strchr(whitespaces, *s))
		s++;
	*ps = s;
	return (r);
}

t_cmd	*buildexec(t_env *env)
{
	t_exec	*cmd;

	cmd = malloc(sizeof(t_exec));
	memset(cmd, 0, sizeof(t_exec)); // be carfull in this line;
	cmd->type = EXEC;
	cmd->env = env;
	return ((t_cmd *)cmd);
}

t_cmd	*buildpipe(t_env *env, t_cmd *left, t_cmd *right)
{
	t_pipe	*cmd;

	cmd = malloc(sizeof(t_pipe));
	cmd->type = PIPE;
	cmd->left = left;
	cmd->right = right;
	cmd->env = env;
	return ((t_cmd *)cmd);
}

t_cmd	*buildredir(t_cmd *cmd, char *f, int oflag, int fd)
{
	t_redir	*rcmd;

	rcmd = malloc(sizeof(t_redir));
	rcmd->type = REDIR;
	rcmd->cmd = cmd;
	rcmd->f = f;
	rcmd->oflag = oflag;
	rcmd->fd = fd;
	rcmd->env = cmd->env;
	return ((t_cmd *)rcmd);
}

t_cmd	*parseredir(t_env *env, t_cmd *cmd, char **pb, char *pe)
{
	int		tkn;
	char	*s;
	char	*e;
	char	*fn;

	while (cmd && peek(pb, pe, "<>"))
	{
		tkn = gettoken(pb, pe, 0, 0);
		if (gettoken(pb, pe, &s, &e) != 'x')
		{
			ft_putstr_fd("syntax error\n", 2);
			updateenv(env, "?", ft_itoa(258));
			return (NULL);
		}
		fn = ft_strdup(s, e);
		if (tkn == '<')
			cmd = buildredir(cmd, fn, O_RDONLY, 0);
		else if (tkn == '>')
			cmd = buildredir(cmd, fn, O_WRONLY | O_CREAT | O_TRUNC, 1);
		else if (tkn == '+')
			cmd = buildredir(cmd, fn, O_WRONLY | O_CREAT | O_APPEND, 1);
		else if (tkn == '-')
			cmd = buildheredoc(cmd, &fn, O_CREAT | O_RDWR);
	}
	return (cmd);
}

int envonly(char *s1)
{
	if (!strchr(s1, '\'') && !strchr(s1, '"'))
		return (1);
	return (0);
}

char	**append_argv(char **argv, char *arg)
{
	int i;
	int v;
	char **tmp;

	i = 0;
	if (!arg)
		return (argv);
	while (argv && argv[i])
		i++;
	tmp = malloc(sizeof(char *) * (i + 2));
	v = 0;
	while (argv && argv[v])
	{
		tmp[v] = strdup(argv[v]);
		free(argv[v]);
		v++;
	}
	tmp[v] = strdup(arg);
	tmp[v + 1] = NULL;
	free(argv);
	free(arg);
	return (tmp);
}
t_cmd	*parseexec(t_env *env, char **pb, char *ep)
{
	int		tkn;
	int		idx;
	char	*s;
	char	*e;
	t_cmd	*rcmd;
	t_exec	*cmd;

	idx = 0;
	rcmd = buildexec(env);
	cmd = (t_exec *)rcmd;
	rcmd = parseredir(env, rcmd, pb, ep);
	if (!rcmd)
		return (NULL);
	while (!peek(pb, ep, "|"))
	{
		if (idx > 1024) // We should protect the max of argument a command can have
			return (0);
		tkn = gettoken(pb, ep, &s, &e);
		if (!tkn)
			break ;
		if (tkn != 'x')
			return (NULL);
		char *s1 = ft_strdup(s, e);
		char *s2 = expendenv(env, s1, 0);
		//if (idx != 0 && strcmp(cmd->argv[idx - 1], "export") != 0 && strcmp(s1, s2) != 0)
		if (strcmp(s1, s2) != 0 && envonly(s1))
		{
			char *s22 = normilize(s2, s2 + strlen(s2));
			char **s = ft_splitv2(s22, ' ');
			int i = -1;
			while (s && s[++i])
				cmd->argv = append_argv(cmd->argv, s[i]);
			free(s22);
		}
		else
			cmd->argv = append_argv(cmd->argv, normilize(s2, s2 + strlen(s2)));
		rcmd = parseredir(env, rcmd, pb, ep);
		free(s1);
		free(s2);
	}
	return (rcmd);
}

t_cmd	*parsepipe(t_env *env, char **pb, char *ep)
{
	t_cmd	*cmd;

	cmd = parseexec(env, pb, ep);
	if (!cmd)
		return (NULL);
	if (peek(pb, ep, "|"))
	{
		gettoken(pb, ep, 0, 0);
		if (!(**pb) || **pb == '|' || (cmd->type == EXEC && ((t_exec*)cmd)->argv == NULL))
		{
			ft_putstr_fd("syntax error near unexpected token `|'\n", 2);
			updateenv(env, "?", ft_itoa(258));
			return (NULL);
		}
		cmd = buildpipe(env, cmd, parsepipe(env, pb, ep));
	}
	return (cmd);
}

// for printing
void	print(t_cmd *cmd)
{
	int		i;
	t_exec	*execcmd;
	t_pipe	*pipecmd;
	t_redir	*redircmd;

	if (!cmd)
		return ;
	if (cmd->type == EXEC)
	{
		i = 0;
		printf("EXEC: ");
		execcmd = (t_exec *)cmd;
		while (execcmd->argv[i] != NULL)
		{
			printf("[%d] %s", i, execcmd->argv[i]);
			i++;
		}
		printf("\n");
	}
	else if (cmd->type == PIPE)
	{
		printf("PIPE: \n");
		pipecmd = (t_pipe *)cmd;
		print(pipecmd->left);
		print(pipecmd->right);
	}
	else if (cmd->type == REDIR)
	{
		redircmd = (t_redir *)cmd;
		printf("REDIR: \nfile: [%s]\n", redircmd->f);
		print(redircmd->cmd);
	}
	else
		printf("unknown type\n");
}

void	bordercmd(t_cmd *cmd)
{
	t_pipe	*pipecmd;
	t_redir	*redircmd;

	if (!cmd)
		return ;
	if (cmd->type == PIPE)
	{
		pipecmd = (t_pipe *)cmd;
		bordercmd(pipecmd->left);
		bordercmd(pipecmd->right);
	}
	else if (cmd->type == REDIR)
	{
		redircmd = (t_redir *)cmd;
		if (!redircmd->f)
		{
			bordercmd(redircmd->cmd);
			return ;
		}
		bordercmd(redircmd->cmd);
	}
}

void	revredir(t_cmd **cmd)
{
	t_pipe	*pipecmd;
	t_cmd	*head;
	t_cmd	*next;
	t_cmd	*prev;
	t_redir	*tmp;
	t_redir	*aa;

	if (!cmd || !*cmd)
		return ;
	if ((*cmd)->type == PIPE)
	{
		pipecmd = (t_pipe *)*cmd;
		revredir(&pipecmd->left);
		revredir(&pipecmd->right);
	}
	else if ((*cmd)->type == REDIR)
	{
		head = *cmd;
		next = head;
		prev = NULL;
		while (head->type != EXEC)
		{
			tmp = (t_redir *)head;
			next = tmp->cmd;
			tmp->cmd = prev;
			prev = head;
			head = next;
		}
		aa = (t_redir *)*cmd;
		aa->cmd = head;
		*cmd = prev;
	}
}

t_cmd	*getcmd(t_env *env, char **pb, char *ep)
{
	t_pipe	*p;
	t_cmd	*cmd;

	cmd = parsepipe(env, pb, ep);
	if (!cmd || *pb != ep)
		return (clean_cmd(cmd), NULL); // error: line processing not completed. example: "ls | | |"
	if (cmd->type == PIPE)
	{
		p = (t_pipe *)cmd;
		while (p->right && p->right->type == PIPE)
			p = (t_pipe *)p->right;
		if (!p->right)
			return (clean_cmd(cmd), NULL);
	}
	bordercmd(cmd);
	revredir(&cmd);
	//print(cmd);
	return (cmd);
}

t_cmd	*parseline(t_env *env, char *s)
{
	char	*pe;
	t_cmd	*cmd;

	pe = s + ft_strlen(s);
	cmd = getcmd(env, &s, pe);
	return (cmd);
}

int	main(int argc, char *argv[], char *envp[])
{
	char	*s;
	t_env	*env;
	t_cmd	*ast;

	(void)argc;
	(void)argv;
	env = preenv(envp);
	rl_catch_signals = 0;
	signal(SIGINT, hundlesignal);
	signal(SIGQUIT, SIG_IGN);
	while (1)
	{
		signal(SIGINT, hundlesignal);
		if (WTERMSIG(nmb))
			hundl_sig(env);
		write(1, "$ ", 2);
		s = get_next_line(1);
		if (!s)
		{
			clear_history();
			printf("exit\n");
			char *tmp;
			tmp = getenvvalue(env, strdup("?"));
			int  rt = atoi(tmp);
			free(tmp);
			clean_env(env);
			exit(rt % 256);
		}
		else if (s[0] && s[0] != '\n')
		{
			char **ss = ft_splitv2(s, '\n');
			free(s);
			s = strdup(ss[0]);
			free(ss[0]);
			free(ss[1]);
			free(ss);
			//add_history(s);
			ast = parseline(env, s);
			if (!ast)
			{
				free(s);
				continue;
			}
			//printf("run_cmd: [%p] [%d]\n", ast, ast->type);
			if (ast->type != PIPE)
				run_cmd_solo(ast);
			else
				run_cmd(ast);
			//printf("clean_cmd: [%p]\n", ast);
			clean_cmd(ast);
		}
		free(s);
	}
	return (0);
}
// int	main(int argc, char *argv[], char *envp[])
// {
// 	char	*s;
// 	t_env	*env;
// 	t_cmd	*ast;

// 	(void)argc;
// 	(void)argv;
// 	env = preenv(envp);
// 	rl_catch_signals = 0;
// 	signal(SIGINT, hundlesignal);
// 	signal(SIGQUIT, SIG_IGN);
// 	while (1)
// 	{
// 		signal(SIGINT, hundlesignal);
// 		if (WTERMSIG(nmb))
// 			hundl_sig(env);
// 		s = readline("$ ");
// 		if (!s)
// 		{
// 			clear_history();
// 			printf("exit\n");
// 			char *tmp;
// 			tmp = getenvvalue(env, strdup("?"));
// 			int  rt = atoi(tmp);
// 			free(tmp);
// 			clean_env(env);
// 			exit(rt % 256);
// 		}
// 		else if (s[0])
// 		{
// 			add_history(s);
// 			ast = parseline(env, s);
// 			if (!ast)
// 			{
// 				free(s);
// 				continue;
// 			}
// 			//printf("run_cmd: [%p] [%d]\n", ast, ast->type);
// 			if (ast->type != PIPE)
// 				run_cmd_solo(ast);
// 			else
// 				run_cmd(ast);
// 			//printf("clean_cmd: [%p]\n", ast);
// 			clean_cmd(ast);
// 		}
// 		free(s);
// 	}
// 	return (0);
// }

void	run_cmd_solo(t_cmd *ast)
{
	int		status;
	pid_t	pid;
	struct  termios st;

	tcgetattr(0,&st);
	if (run_builtin_parent(ast) != -1)
		return ;
	
	pid = fork();
	signal(SIGINT, SIG_IGN);
	if (pid == 0)
	{
		signal(SIGQUIT, SIG_DFL);
		signal(SIGINT, SIG_DFL);
		run_cmd(ast);
	}
	waitpid(pid, &status, 0);
	tcsetattr(0,0,&st);
	if(WIFEXITED(status))
		updateenv(ast->env, "?", ft_itoa(WEXITSTATUS(status)));
	else
		nmb = status;
}

void hundl_sig(t_env *env)
{
	if (nmb == 500)
		updateenv(env, "?", ft_itoa(1));
	else
	{
		signal(SIGKILL, SIG_IGN);
		printf("\n");
		if (WTERMSIG(nmb) == SIGINT)
			updateenv(env, "?", ft_itoa(1));
		else
			updateenv(env, "?", ft_itoa(WTERMSIG(nmb) + 128));
	}
	nmb = 0;
}
