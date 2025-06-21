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
    if (pip->right->type == PIPE)
        run_cmd((t_cmd *)pip->right);
    else
    { 
        pid2 = fork();
        if (pid2 == 0)
        {
            dup2(pipefd[0], 0);
            close(pipefd[1]);
            close(pipefd[0]);
            run_cmd((t_cmd *)pip->right);
            exit(0);
        }
        waitpid(pid2, NULL, 0);
    }
    close(pipefd[0]);
    close(pipefd[1]);
    waitpid(pid1, NULL, 0);
}
// void run_pipe(t_cmd *ast)
// {
//     t_pipe   *pip;
//     int  pipefd[2];
//     pid_t   pid;

//     pip = (t_pipe *)ast;
//     pipe(pipefd);
//     pid = fork();
//     if (pid == 0)
//     {
//         close(pipefd[0]);
//         dup2(pipefd[1], STDOUT_FILENO);
//         close(pipefd[1]);
//         run_cmd((t_cmd *)pip->left);
//         exit(1);
//     }
//     else
//     {
//         close(pipefd[1]);
//         dup2(pipefd[0], STDIN_FILENO);
//         close(pipefd[0]);
//         run_cmd((t_cmd *)pip->right);
//         waitpid(pid, NULL, 0);
//     }
// }

void run_exec(t_cmd *ast)
{
	// int		pid;
    char    *path;
    t_exec	*exec;

    if (!ast)
        return ;
    exec = (t_exec *)ast;
	if (!exec->argv[0])
		return ;
        // START OF built-in
        if (!strcmp(exec->argv[0], "echo"))
        {
            echocmd(exec->argv);
            return ;
        }
        if (!strcmp(exec->argv[0], "export"))
        {
            exportcmd(exec->argv, env);
            return ;
        }
		if (!strcmp(exec->argv[0], "unset"))
        {
            unsetcmd(exec->argv, &env);
            return ;
        }
		if (!strcmp(exec->argv[0], "env"))
        {
            envcmd(env);
            return ;
        }
		if (!strcmp(exec->argv[0], "exit"))
        {
            int status = exitcmd(exec->argv);
            printf("exit status: [%d]\n", status);
            exit(status);
        }
		if (!strcmp(exec->argv[0], "cd"))
        {
			if (cdcmd(exec->argv) == 0)
            {
                char pwd[PATH_MAX];
                char *oldpwd = getenvvalue(env, strdup("PWD"));
                getcwd(pwd, PATH_MAX);
                updateenv(env, NULL, "OLDPWD", oldpwd);
                updateenv(env, NULL, "PWD", strdup(pwd));
            }
            return ;
        }
        // END OF built-in
		path = get_path(exec->argv[0]);
        execve(path, exec->argv, NULL);
        perror("execv");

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
    if (red->f == NULL)
    {
        fd  = red->fd;
        red->fd = 0;
    }
    else
        fd = open(red->f, red->oflag, 0644);
    old_fd = dup(red->fd);
    if (fd == -1)
        return(perror("open"));
    if (dup2(fd, red->fd) == -1)
    {
        close(fd);
        return( perror("dup2"));
    }
    close(fd);
    run_cmd(red->cmd);
    dup2(old_fd, red->fd);
}


char    *ft_strdup(char *p, char *pe)
{
    size_t    n;
    char    *s;

    n = (pe - p) + 1;
    s = malloc(n);
    if (!s)
        return (NULL);
    strlcpy(s, p, n);
    return (s);
}
t_cmd *buildheredoc(t_cmd *cmd, char *s ,char *e, int oflag)
{
    char    *str;
    int fd;
    int fd2;

    s = ft_strdup(s, e);
    fd = open("/tmp/filered", oflag, 0644);
    fd2 = open("/tmp/filered", oflag, 0644);
    unlink("/tmp/filered");
    while (1)
    {
        str = readline(">");
        if (!str || !str_cmp(str, s))
        {
            free(str);
            break;
        }
        write(fd, str, strlen(str));
        write(fd, "\n", 1);
        free(str);
    }
    close(fd);
    cmd = buildredir(cmd, NULL, NULL, oflag, fd2);
    return(cmd);
}

int str_cmp(char *s1, char *s2)
{
    int i;

    i = 0;
    if (!s1 || !s2)
        return(1);
    while (s1[i] && s2[i])
    {
        if(s1[i] != s2[i])
            return(1);
        i++;
    }
    return(s1[i]- s2[i]);
}
void hundlesignal(int sig)
{
    if(sig == SIGINT)
    {
        write(1,"\n", 1);
        rl_on_new_line();
        rl_replace_line("",0);
        rl_redisplay();
        // sigc = 0;
    }
}
