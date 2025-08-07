/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_system_command.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 20:54:53 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:50:47 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_cmd(t_data *cmd)
{
	if (cmd->command)
	{
		if (ft_strcmp(cmd->command, "echo") == 0
			|| ft_strcmp(cmd->command, "env") == 0
			|| ft_strcmp(cmd->command, "unset") == 0
			|| ft_strcmp(cmd->command, "export") == 0
			|| ft_strcmp(cmd->command, "cd") == 0
			|| ft_strcmp(cmd->command, "pwd") == 0
			|| ft_strcmp(cmd->command, "exit") == 0)
			return (1);
	}
	return (0);
}

char	*append_path_to_command(t_data *cmd, char **env)
{
	char	*path;
	char	*path_temp;
	char	*path_and_command;
	int		idx[2];

	path = cut_value_from_env("PATH", env);
	path_and_command = ft_strdup(cmd->command);
	idx[0] = 0;
	while (idx[0] >= 0 && access(path_and_command, F_OK) == -1)
	{
		idx[1] = ft_find_c(path, ':', idx[0], ft_strlen(path)) - path;
		path_temp = ft_substr(path, idx[0], idx[1] - idx[0]);
		ft_strappend(&path_temp, "/");
		free(path_and_command);
		path_and_command = ft_strjoin(path_temp, cmd->command);
		free(path_temp);
		idx[0] = idx[1] + 1;
	}
	if (access(path_and_command, F_OK) == -1)
	{
		free(path_and_command);
		path_and_command = NULL;
	}
	free(path);
	return (path_and_command);
}

void	execute_non_builtin_cmd(t_data *cmd, char *path_and_command, char **env)
{
	char		**argv;
	int			i;
	struct stat	buf;

	argv = ft_calloc(2, sizeof(char *));
	argv[0] = ft_strdup(cmd->command);
	i = 0;
	while (cmd->option[i])
	{
		argv = ft_realloc(argv,
				(i + 2) * sizeof(char *), (i + 3) * sizeof(char *));
		argv[i + 1] = ft_strdup(cmd->option[i]);
		i++;
	}
	execve(path_and_command, argv, env);
	free(path_and_command);
	free_2d_arr((void **)argv);
	stat(cmd->command, &buf);
	if (S_ISDIR(buf.st_mode))
		write(STDERR, "bash: Is a directory\n", 21);
}

void	non_builtin_cmd(t_data *cmd, char **env)
{
	char	*path_and_command;
	char	*temp;

	path_and_command = append_path_to_command(cmd, env);
	if (path_and_command == NULL)
	{
		if (cmd->command[0] == '.' || ft_strchr(cmd->command, '/'))
			write(STDERR, "bash: No such file or directory\n", 32);
		else
		{
			temp = ft_strjoin("bash: ", cmd->command);
			ft_strappend(&temp, ": command not found\n");
			ft_putstr_fd(temp, STDERR);
			free(temp);
		}
		cmd->exit = 127;
		return ;
	}
	execute_non_builtin_cmd(cmd, path_and_command, env);
}
