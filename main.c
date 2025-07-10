#include "header.h"

int				g_sig;

int	peek(char **ps, char *es, char *tokn)
{
	char	*s;

	s = *ps;
	while (s < es && ft_strchr(whitespaces, *s))
		s++;
	*ps = s;
	return (*s && ft_strchr(tokn, *s));
}

static void	skip_whitespace(char **s, char *pe)
{
	while (*s < pe && ft_strchr(whitespaces, **s))
		(*s)++;
}

static void	set_end_and_skip(char **end, char **s, char *pe)
{
	if (end)
		*end = *s;
	skip_whitespace(s, pe);
}

static void	handle_redirect_left(char **s, int *r)
{
	(*s)++;
	if (**s == '<')
	{
		*r = '-';
		(*s)++;
	}
}

static void	handle_redirect_right(char **s, int *r)
{
	(*s)++;
	if (**s == '>')
	{
		*r = '+';
		(*s)++;
	}
}

static int	handle_word(char **s, char *pe, int *r)
{
	int	c;

	*r = 'x';
	while (*s < pe && !ft_strchr("<|> ", **s))
	{
		c = **s;
		if (c == '\'' || c == '\"')
		{
			(*s)++;
			while (*s < pe && **s != c)
				(*s)++;
			if (**s != c)
			{
				ft_putstr_fd("quotes not balanced\n", 2);
				return (0);
			}
		}
		(*s)++;
	}
	return (1);
}

int	gettoken(char **ps, char *pe, char **start, char **end)
{
	int		r;
	int		c;
	char	*s;

	s = *ps;
	while (s < pe && ft_strchr(whitespaces, *s))
		s++;
	if (start)
		*start = s;
	r = *s;
	if (r == '\0')
		return (r = 0, skip_whitespace(&s, pe), *ps = s, r);
	if (r == '|')
		return (s++, set_end_and_skip(end, &s, pe), *ps = s, r);
	if (r == '<')
		return (handle_redirect_left(&s, &r), set_end_and_skip(end, &s, pe),
			*ps = s, r);
	if (r == '>')
		return (handle_redirect_right(&s, &r), set_end_and_skip(end, &s, pe),
			*ps = s, r);
	return (handle_word(&s, pe, &r), set_end_and_skip(end, &s, pe), *ps = s, r);
}

t_cmd	*buildexec(t_env *env)
{
	t_exec	*cmd;

	cmd = malloc(sizeof(t_exec));
	ft_memset(cmd, 0, sizeof(t_exec));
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
			return (clean_cmd(cmd), NULL);
		}
		fn = ft_strdupv2(s, e);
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

int	envonly(char *s1)
{
	if (!ft_strchr(s1, '\'') && !ft_strchr(s1, '"'))
		return (1);
	return (0);
}

char	**append_argv(char **argv, char *arg)
{
	int		i;
	int		v;
	char	**tmp;

	i = 0;
	if (!arg)
		return (argv);
	while (argv && argv[i])
		i++;
	tmp = malloc(sizeof(char *) * (i + 2));
	v = 0;
	while (argv && argv[v])
	{
		tmp[v] = ft_strdup(argv[v]);
		free(argv[v]);
		v++;
	}
	tmp[v] = ft_strdup(arg);
	tmp[v + 1] = NULL;
	free(argv);
	free(arg);
	return (tmp);
}
static int		handle_token_expansion(t_env *env, char *s, char *e,
					t_exec *cmd);
static int		expand_multiple_args(char *s2, t_exec *cmd);
static int		expand_single_arg(char *s2, t_exec *cmd);

static int	process_token(t_env *env, char **pb, char *ep, t_exec *cmd)
{
	int		tkn;
	char	*s;
	char	*e;

	tkn = gettoken(pb, ep, &s, &e);
	if (!tkn)
		return (0);
	if (tkn != 'x')
		return (0);
	return (handle_token_expansion(env, s, e, cmd));
}

static int	handle_token_expansion(t_env *env, char *s, char *e, t_exec *cmd)
{
	char	*s1;
	char	*s2;
	int		result;

	s1 = ft_strdupv2(s, e);
	s2 = expendenv(env, s1, 0);
	if (ft_strcmp(s1, s2) != 0 && envonly(s1))
		result = expand_multiple_args(s2, cmd);
	else
		result = expand_single_arg(s2, cmd);
	free(s1);
	free(s2);
	return (result);
}

static int	expand_multiple_args(char *s2, t_exec *cmd)
{
	char	*s22;
	char	**s23;
	int		i;

	s22 = normilize(s2, s2 + ft_strlen(s2));
	s23 = ft_splitv2(s22, ' ');
	i = -1;
	while (s23 && s23[++i])
		cmd->argv = append_argv(cmd->argv, s23[i]);
	free(s23);
	free(s22);
	return (1);
}

static int	expand_single_arg(char *s2, t_exec *cmd)
{
	char	*normalized;

	normalized = normilize(s2, s2 + ft_strlen(s2));
	cmd->argv = append_argv(cmd->argv, normalized);
	return (1);
}

t_cmd	*parseexec(t_env *env, char **pb, char *ep)
{
	int		idx;
	t_cmd	*rcmd;
	t_exec	*cmd;

	idx = 0;
	rcmd = buildexec(env);
	if (!rcmd)
		return (NULL);
	cmd = (t_exec *)rcmd;
	rcmd = parseredir(env, rcmd, pb, ep);
	if (!rcmd)
		return (NULL);
	while (rcmd && !peek(pb, ep, "|"))
	{
		if (idx > 1024)
			return (NULL);
		if (!process_token(env, pb, ep, cmd))
			break ;
		rcmd = parseredir(env, rcmd, pb, ep);
		idx++;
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
		if (!(**pb) || **pb == '|' || (cmd->type == EXEC
				&& ((t_exec *)cmd)->argv == NULL))
		{
			ft_putstr_fd("syntax error near unexpected token `|'\n", 2);
			updateenv(env, "?", ft_itoa(258));
			return (clean_cmd(cmd), NULL);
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
static t_cmd	*get_next_cmd(t_cmd *cmd);
static void		set_next_cmd(t_cmd *cmd, t_cmd *next);

static void	reverse_redir_chain(t_cmd **cmd)
{
	t_cmd	*head;
	t_cmd	*next;
	t_cmd	*prev;
	t_redir	*first_redir;

	head = *cmd;
	prev = NULL;
	first_redir = (t_redir *)*cmd;
	while (head->type != EXEC)
	{
		next = get_next_cmd(head);
		set_next_cmd(head, prev);
		prev = head;
		head = next;
	}
	first_redir->cmd = head;
	*cmd = prev;
}

static t_cmd	*get_next_cmd(t_cmd *cmd)
{
	t_redir	*redir;

	if (cmd->type == REDIR)
	{
		redir = (t_redir *)cmd;
		return (redir->cmd);
	}
	return (NULL);
}

static void	set_next_cmd(t_cmd *cmd, t_cmd *next)
{
	t_redir	*redir;

	if (cmd->type == REDIR)
	{
		redir = (t_redir *)cmd;
		redir->cmd = next;
	}
}

void	revredir(t_cmd **cmd)
{
	t_pipe	*pipecmd;

	if (!cmd || !*cmd)
		return ;
	if ((*cmd)->type == PIPE)
	{
		pipecmd = (t_pipe *)*cmd;
		revredir(&pipecmd->left);
		revredir(&pipecmd->right);
	}
	else if ((*cmd)->type == REDIR)
		reverse_redir_chain(cmd);
}

t_cmd	*getcmd(t_env *env, char **pb, char *ep)
{
	t_pipe	*p;
	t_cmd	*cmd;

	cmd = parsepipe(env, pb, ep);
	if (!cmd || *pb != ep)
		return (clean_cmd(cmd), NULL);
		// error: line processing not completed. example: "ls | | |"
	if (cmd->type == PIPE)
	{
		p = (t_pipe *)cmd;
		while (p->right && p->right->type == PIPE)
			p = (t_pipe *)p->right;
		if (!p->right)
			return (clean_cmd(cmd), NULL);
	}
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

char	*ft_readline(t_env *env)
{
	char	*s;

	signal(SIGINT, hundlesignal);
	if (WTERMSIG(g_sig))
		hundl_sig(env);
	s = readline("$ ");
	if (WTERMSIG(g_sig))
		hundl_sig(env);
	return (s);
}

void	empty_line(t_env *env)
{
	int		rt;
	char	*tmp;

	clear_history();
	ft_putstr_fd("exit\n", 2);
	tmp = getenvvalue(env, ft_strdup("?"));
	rt = ft_atoi(tmp);
	free(tmp);
	clean_env(env);
	exit(rt % 256);
}

void	parse_and_execute(t_env *env, char *s)
{
	t_cmd	*ast;

	ast = parseline(env, s);
	if (!ast)
		return ;
	if (ast->type != PIPE)
		run_cmd_solo(ast);
	else
		run_cmd(ast);
	clean_cmd(ast);
}
int	main(int argc, char *argv[], char *envp[])
{
	char	*s;
	t_env	*env;

	(void)argc;
	(void)argv;
	env = preenv(envp);
	rl_catch_signals = 0;
	signal(SIGQUIT, SIG_IGN);
	while (1)
	{
		s = ft_readline(env);
		if (!s)
			empty_line(env);
		else if (s[0])
		{
			add_history(s);
			parse_and_execute(env, s);
		}
		free(s);
	}
	return (0);
}
void	run_cmd_solo(t_cmd *ast)
{
	int				status;
	pid_t			pid;
	struct termios	st;

	tcgetattr(0, &st);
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
	tcsetattr(0, 0, &st);
	if (WIFEXITED(status))
		updateenv(ast->env, "?", ft_itoa(WEXITSTATUS(status)));
	else
		g_sig = status;
}

void	hundl_sig(t_env *env)
{
	if (g_sig == 500)
		updateenv(env, "?", ft_itoa(1));
	else
	{
		signal(SIGKILL, SIG_IGN);
		printf("\n");
		if (WTERMSIG(g_sig) == SIGINT)
			updateenv(env, "?", ft_itoa(1));
		else
			updateenv(env, "?", ft_itoa(WTERMSIG(g_sig) + 128));
	}
	g_sig = 0;
}
