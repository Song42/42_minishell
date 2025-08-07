/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_handle.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 20:56:11 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:50:22 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_pipe(int (**pipe_)[2], t_data **cmd, int flag)
{
	int	i;

	i = 0;
	if (flag == 1)
	{
		heredoc_handle(cmd);
		*pipe_ = NULL;
	}
	while (cmd[i + 1])
	{
		if (flag == 1)
		{
			*pipe_ = ft_realloc(*pipe_, i * sizeof(int *),
					(i + 1) * sizeof(int *));
			pipe((*pipe_)[i]);
		}
		else
		{
			close((*pipe_)[i][STDIN]);
			close((*pipe_)[i][STDOUT]);
		}
		i++;
	}
	if (flag == 0)
		free(*pipe_);
}

void	handle_fd(int fd[2], int pid, int flag)
{
	if (pid == -1)
	{
		if (flag == 1)
		{
			fd[STDIN] = dup(STDIN);
			fd[STDOUT] = dup(STDOUT);
		}
		else
		{
			dup2(fd[STDIN], STDIN);
			dup2(fd[STDOUT], STDOUT);
			close(fd[STDIN]);
			close(fd[STDOUT]);
		}
	}
}

int	set_fd_for_redir(int *fd_in, int *fd_out, t_redir *redir, t_data *cmd)
{
	if (redir->op == IN || redir->op == HEREDOC)
	{
		*fd_in = open(redir->file, O_RDONLY);
		if (*fd_in == -1)
		{
			write(STDERR, "bash: No such file or directory\n", 32);
			if (cmd->pid == 0)
				exit(1);
			cmd->exit = 1;
			return (0);
		}
	}
	if (redir->op == OUT)
		*fd_out = open(redir->file, O_CREAT | O_WRONLY | O_TRUNC, 0664);
	if (redir->op == APPEND)
		*fd_out = open(redir->file, O_CREAT | O_WRONLY | O_APPEND, 0664);
	return (1);
}

int	handle_redir(t_data *cmd)
{
	int	fd_in;
	int	fd_out;
	int	i;

	i = 0;
	while (cmd->redir[i])
	{
		if (!set_fd_for_redir(&fd_in, &fd_out, cmd->redir[i], cmd))
			return (0);
		if (cmd->redir[i]->op == IN || cmd->redir[i]->op == HEREDOC)
		{
			dup2(fd_in, STDIN);
			close(fd_in);
			if (cmd->redir[i]->op == HEREDOC)
				unlink(cmd->redir[i]->file);
		}
		if (cmd->redir[i]->op == OUT || cmd->redir[i]->op == APPEND)
		{
			dup2(fd_out, STDOUT);
			close(fd_out);
		}
		i++;
	}
	return (1);
}
