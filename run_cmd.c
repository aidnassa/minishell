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
    t_exec *exec;
    char    *cmd;
    char **arg;

    if (!ast)
        return ;
    exec = (t_exec *)ast;
    cmd = exec->argv[0];
    arg = ft_split(cmd, ' ');
    if (!arg)
        return;
    int pid = fork();
    if (pid == 0)
    { 
        execve(get_path(arg[0]), arg, NULL);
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
    static t_redir *file;
    int fd;
    int old_fd;

    red = (t_redir *)ast;
    old_fd = dup(red->fd);
    if (!file)
        file = red;
    if(red->fd == 0)
    {
        if (red->cmd->type == EXEC)
        {
            printf("write file: [%s]\n", file->f);
            fd = open(file->f, file->oflag, 0777);
            file = 0;
        }
        else
            fd = open(red->f, red->oflag, 0777);
        if (fd == -1)
        {    
            perror("open");
            return;
        }
        if (dup2(fd, 0) == -1)
        {
            perror("dup2");
            close(fd);
            return;
        }
        close(fd);
        run_cmd(red->cmd);
    }
    
    if(red->fd == 1)
    {
        if (red->cmd->type == EXEC)
        {
            fd = open(red->f, red->oflag, 0777);
            fd = open(file->f, file->oflag, 0777);
            file = 0;
        }
        else
            fd = open(red->f, red->oflag, 0777);
        if (fd == -1)
        {    
            perror("open");
            return;
        }
        if (dup2(fd, 1) == -1)
        {
            perror("dup2");
            close(fd);
            return;
        }
        close(fd);
        run_cmd(red->cmd);
    }
    dup2(old_fd, red->fd);
    return;
}
