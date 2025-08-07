/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_command.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 20:54:34 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:49:43 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	cmd_name(t_data *cmd, char *str)
{
	if (cmd->command)
		return (ft_strcmp(cmd->command, str) == 0);
	return (0);
}

void	execute_command(t_data *cmd, char ***env)
{
	if (cmd_name(cmd, "echo"))
		ft_echo(cmd);
	else if (cmd_name(cmd, "env"))
		ft_env(*env);
	else if (cmd_name(cmd, "unset"))
		ft_unset(cmd, *env);
	else if (cmd_name(cmd, "export"))
		ft_export(cmd, env);
	else if (cmd_name(cmd, "cd"))
		ft_cd(cmd, env);
	else if (cmd_name(cmd, "pwd"))
		ft_pwd();
	else if (cmd_name(cmd, "exit"))
		ft_exit(cmd);
	else if (cmd->command)
		non_builtin_cmd(cmd, *env);
	if (cmd->pid == 0)
		exit(cmd->exit);
}

void	ft_waitpid(t_data **cmd)
{
	int	i;
	int	status;

	i = 0;
	while (cmd[i])
	{
		if (cmd[i + 1])
			waitpid(cmd[i]->pid, NULL, 0);
		else
		{
			waitpid(cmd[i]->pid, &status, 0);
			if (WIFEXITED(status))
			{
				g_exit_status = WEXITSTATUS(status);
				return ;
			}
		}
		i++;
	}
	if (g_exit_status == 0)
		g_exit_status = cmd[0]->exit;
}

void	exec_cmd(t_data **cmd, char ***env)
{
	int	(*pipe_)[2];
	int	fd[2];
	int	i;

	handle_pipe(&pipe_, cmd, 1);
	i = -1;
	while (cmd[++i])
	{
		if (!builtin_cmd(cmd[i]) || i > 0 || cmd[i + 1])
			cmd[i]->pid = fork();
		if (cmd[i]->pid == 0 || cmd[i]->pid == -1)
		{
			if (i > 0)
				dup2(pipe_[i - 1][STDIN], STDIN);
			if (cmd[i + 1])
				dup2(pipe_[i][STDOUT], STDOUT);
			handle_pipe(&pipe_, cmd, 0);
			handle_fd(fd, cmd[i]->pid, 1);
			if (handle_redir(cmd[i]))
				execute_command(cmd[i], env);
			handle_fd(fd, cmd[i]->pid, 0);
		}
	}
	handle_pipe(&pipe_, cmd, 0);
	ft_waitpid(cmd);
}
