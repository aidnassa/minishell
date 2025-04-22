#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>

#define whitespace "\t\v\n\r "

typedef enum e_type
{
	EXEC = 100,
	PIPE,
	REDIR
} t_type;

typedef struct s_cmd
{
	t_type	type;
}	t_cmd;

typedef	struct	s_exec
{
	t_type	type;
	char 	*argv[64];
	char 	*eargv[64];
}	t_exec;

typedef struct	s_pipe
{
	t_type	type;
	t_cmd	*left;
	t_cmd	*right;
}	t_pipe;

typedef struct s_redir
{
	t_type	type;
	int		fd;
	int		oflag;
	char	*f;
	char	*ef;
	t_cmd	*cmd;
} t_redir;

int	peek(char **ps, char *es, char *tokn)
{
	char *s;

	s = *ps;
	while (s < es && strchr(whitespace, *s))
		s++;
	*ps = s;
	return (*s && strchr(tokn, *s));
}

size_t	ft_strlen(char *s)
{
	size_t len;

	len = 0;
	while (*(s++))
		len++;
	return (len);
}

int	gettoken(char **ps, char *pe, char **start, char **end)
{
	int	r;
	int	c;
	char *s;

	s = *ps;
	while (s < pe && strchr(whitespace, *s))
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
		while (s < pe && !strchr("<|>", *s))
		{
				c = *s;
				if (c == '\'' || c == '\"')
				{
					s++;
					while (s < pe && *s != c)
						s++;
					if (*s != c)
						printf("quotes not balanced\n");
				}
				s++;
		}
	}
	if (end)
		*end = s;
	while (s < pe && strchr(whitespace, *s))
		s++;
	*ps = s;
	return (r);
}

t_cmd	*buildexec(void)
{
	t_exec *cmd;
	
	cmd = malloc(sizeof(t_exec));
	memset(cmd, 0, sizeof(t_exec)); // be carfull in this line;
	cmd->type = EXEC;
	return ((t_cmd *) cmd);
}

t_cmd	*buildpipe(t_cmd *left, t_cmd *right)
{
	t_pipe	*cmd;

	cmd = malloc(sizeof(t_pipe));
	cmd->type = PIPE;
	cmd->left = left;
	cmd->right = right;
	return ((t_cmd *) cmd);
}

t_cmd	*buildredir(t_cmd *cmd, char *s, char *e, int oflag, int fd)
{
	t_redir	*rcmd;

	rcmd = malloc(sizeof(t_redir));
	rcmd->type = REDIR;
	rcmd->cmd = cmd;
	rcmd->f = s;
	rcmd->ef = e;
	rcmd->oflag = oflag;
	rcmd->fd = fd;
	return ((t_cmd *) rcmd);
}

t_cmd	*parseredir(t_cmd *cmd, char **pb, char *pe)
{
	int tkn;
	char *s;
	char *e;

	while (peek(pb, pe, "<>"))
	{
		tkn = gettoken(pb, pe, 0, 0);
		if (gettoken(pb, pe, &s, &e) != 'x')
		{
			printf("syntax error\n");
			return (0);
		}
		if (tkn == '<')
			cmd = buildredir(cmd, s, e, O_RDONLY, 0);
		else if (tkn == '>')
			cmd = buildredir(cmd, s, e, O_WRONLY|O_CREAT|O_TRUNC, 1);
		else if (tkn == '+')
			cmd = buildredir(cmd, s, e, O_WRONLY|O_CREAT, 1);
		// heredoc here.
	}
	return (cmd);
}

t_cmd	*parseexec(char **pb, char *ep)
{
	int		tkn;
	int		idx;
	char	*s;
	char	*e;
	t_cmd	*rcmd;
	t_exec	*cmd;

	idx = 0;
	rcmd = buildexec();
	cmd = (t_exec *)rcmd;
	rcmd = parseredir(rcmd, pb, ep);
	while (!peek(pb, ep, "|"))
	{
		if (idx > 64) // [!] we might extend this later.
		{
			printf("parseexec: to many args\n");
			return (0);
		}
		tkn = gettoken(pb, ep, &s, &e);
		if (!tkn)
			break ;
		if (tkn != 'x')
		{
			printf("parseexec: syntax error");
			return (0);
		}
		cmd->argv[idx] = s;
		cmd->eargv[idx] = e;
		idx++;
		rcmd = parseredir(rcmd, pb, ep);
	}
	cmd->argv[idx] = 0;
	cmd->eargv[idx] = 0;
	return (rcmd);
}

t_cmd	*parsepipe(char **pb, char *ep)
{
	t_cmd	*cmd;

	cmd = parseexec(pb, ep);
	if (peek(pb, ep, "|"))
	{
		gettoken(pb, ep, 0, 0);
		if (**pb == 0 || **pb == '|' || (*(t_exec *)cmd).argv[0] == 0) // check if the left and right of PIPE have an EXEC;
		{
			printf("syntax error\n");
			return (0);
		}
		cmd = buildpipe(cmd, parsepipe(pb, ep));
	}
	return (cmd);
}

// for printing
void	print(t_cmd *cmd)
{
	int	i;
	t_exec	*execcmd;
	t_pipe	*pipecmd;
	t_redir	*redircmd;
	
	if (!cmd)
		return ;
	if (cmd->type == EXEC)
	{
		i = 0;
		printf("EXEC: ");
		execcmd = (t_exec *) cmd;
		while (execcmd->argv[i] < execcmd->eargv[i])
		{
			printf("[%d] %s", i, execcmd->argv[i]);
			i++;
		}
		printf("\n");
	}
	else if (cmd->type == PIPE)
	{
		printf("PIPE: \n");
		pipecmd = (t_pipe *) cmd;
		print(pipecmd->left);
		print(pipecmd->right);
	}
	else if (cmd->type == REDIR)
	{
		redircmd = (t_redir *) cmd;
		printf("REDIR: \nfile: %s\n", redircmd->f);
		print(redircmd->cmd);
	}
	else
		printf("unknown type\n");
}

void	bordercmd(t_cmd *cmd)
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
		execcmd = (t_exec *) cmd;
		while (execcmd->argv[i] < execcmd->eargv[i])
			*execcmd->eargv[i++] = 0;
	}
	else if (cmd->type == PIPE)
	{
		pipecmd = (t_pipe *) cmd;
		bordercmd(pipecmd->left);
		bordercmd(pipecmd->right);
	}
	else if (cmd->type == REDIR)
	{
		redircmd = (t_redir *) cmd;
		*redircmd->ef = 0;
		bordercmd(redircmd->cmd);
	}
}

t_cmd	*getcmd(char **pb, char *ep)
{
	t_cmd	*cmd;

	cmd = parsepipe(pb, ep);
	if (*pb != ep)
		return (0); // error: line processing not completed. example: "ls | | |"
	bordercmd(cmd);
	print(cmd);
	return (cmd);
}

void	parseline(char *s)
{
	char *pe;

	pe = s + ft_strlen(s);
	getcmd(&s, pe);
}

int	main(void)
{
	char *s;

	while (1)
	{
		s = readline("$ ");
		if (s[0] != 0)
			parseline(s);
		free(s);
	}
	return (0);
}
