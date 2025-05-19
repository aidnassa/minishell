#include "header.h"
char *str_cat(char *dst, char *src);

void run_cmd(t_cmd *ast)
{
    if (!ast)
        return;
    if (ast->type == EXEC)
        run_exec(ast);
    else if (ast->type == REDIR)
        run_red(ast);
    else if (ast->type == PIPE)
            run_pipe(ast);
    return;
}

void run_pipe(t_cmd *ast)
{
    t_pipe *pip;
    int pipefd[2];
    pid_t pid1;
    pid_t pid2;

    pip = (t_pipe *)ast;
    pipe(pipefd);
    pid1 = fork();
    if (pid1 == 0)
    {
        dup2(pipefd[1], 1);
        close(pipefd[0]);
        close(pipefd[1]);
        run_cmd((t_cmd *)pip->left);
        exit(0);
    }
    pid2 = fork();
    if (pid2 == 0)
    {
        dup2(pipefd[0], 0);
        close(pipefd[1]);
        close(pipefd[0]);
        run_cmd((t_cmd *)pip->right);
        exit(0);
    }
    close(pipefd[0]);
    close(pipefd[1]);
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
}

void run_exec(t_cmd *ast)
{
	int		pid;
    char    *path;
    t_exec	*exec;

    if (!ast)
        return ;
    exec = (t_exec *)ast;
	if (!exec->argv[0])
		return ;
    pid = fork();
    if (pid == 0)
    { 
		path = get_path(exec->argv[0]);
        execve(path, exec->argv, NULL);
        perror("execv");
    }
    else
        waitpid(pid, 0, 0);
}

char    *get_path(char *str)
{
    char *path;
    char **paths;
    int i;
    int flag;
    char *rtn;
    struct stat fileStat;
    i = 0;
    path = getenv("PATH");
    paths = ft_split(path, ':');
    while(paths[i])
    {
        rtn =str_cat(paths[i], str);
        flag = stat(rtn, &fileStat);
        if (flag == 0)  
            return(rtn);
        free(rtn);
        i++;
    }
    return(str);   
}

char *str_cat(char *dst, char *src)
{
    char *rtn;
    int len;
    int i;
    int j;

    if(!dst || !src)
        return(NULL);
    len = strlen(dst) + strlen(src);
    rtn = malloc(len + 2);
    if(!rtn)
        return(NULL);
    i = 0;
    while (dst[i])
    {
        rtn[i] = dst[i];
        i++;
    }
    rtn[i++] = '/';
    j = 0;
    while (src[j])
        rtn[i++] = src[j++];
    rtn[len + 1] = '\0';
    return(rtn);
}

void run_red(t_cmd *ast)
{
    t_redir *red;
    int fd;
    int old_fd;

    red = (t_redir *)ast;
    old_fd = dup(red->fd);
    fd = open(red->f, red->oflag, 0644);
    if (fd == -1)
    {
		perror("open");
        return;
    }
    if (dup2(fd, red->fd) == -1)
    {
		perror("dup2");
		close(fd);
		return;
	}
	close(fd);
	run_cmd(red->cmd);
    dup2(old_fd, red->fd);
    return;
}
