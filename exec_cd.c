/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 20:55:04 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:49:16 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_idx_of_key_from_env(char *key, char **env)
{
	int		i;
	int		position_of_equal;
	char	*key_str;

	i = 0;
	position_of_equal = ft_strchr(key, '=') - key;
	key = ft_substr(key, 0, position_of_equal);
	while (env[i])
	{
		position_of_equal = ft_strchr(env[i], '=') - env[i];
		key_str = ft_substr(env[i], 0, position_of_equal);
		if (ft_strcmp(key_str, key) == 0)
		{
			free(key);
			free(key_str);
			return (i);
		}
		free(key_str);
		i++;
	}
	free(key);
	return (-1);
}

void	add_key_to_env(char *key, char ***env)
{
	int		i;
	char	**temp;

	temp = ft_calloc(2, sizeof(char *));
	i = 0;
	while ((*env)[i])
	{
		temp = ft_realloc(temp, (i + 2) * sizeof(char *),
				(i + 3) * sizeof(char *));
		temp[i] = ft_strdup((*env)[i]);
		i++;
	}
	temp[i] = ft_strdup(key);
	free_2d_arr((void **)*env);
	*env = temp;
}

void	update_new_and_oldpwd_to_env(char *home, char ***env, int flag)
{
	int		idx_of_home;
	char	*temp;

	idx_of_home = get_idx_of_key_from_env(home, *env);
	if (idx_of_home == -1)
		add_key_to_env(home, env);
	else
	{
		if (flag == 1)
		{
			temp = ft_strjoin("OLD", (*env)[idx_of_home]);
			update_new_and_oldpwd_to_env(temp, env, 0);
			free(temp);
		}
		free((*env)[idx_of_home]);
		(*env)[idx_of_home] = ft_strdup(home);
	}
}

void	ft_cd_with_option(t_data *cmd, char ***env)
{
	char	*directory;
	char	path[1024];

	if (cmd->option[0])
	{
		if (chdir(cmd->option[0]) == -1)
		{
			if (access(cmd->option[0], F_OK) == 0)
				write(STDERR, "bash: cd: Not a directory\n", 26);
			else
				write(STDERR,
					"bash: cd: No such file or directory\n", 36);
			cmd->exit = 1;
		}
		else
		{
			getcwd(path, sizeof(path));
			directory = ft_strjoin("PWD=", path);
			update_new_and_oldpwd_to_env(directory, env, 1);
			free(directory);
		}
	}
}

void	ft_cd(t_data *cmd, char ***env)
{
	char	*home;
	char	home_value[1024];

	if (cmd->command && cmd->option[0] == NULL)
	{
		home = cut_value_from_env("HOME", *env);
		if (home[0] == '\0')
		{
			write(STDERR, "bash: cd: HOME not set\n", 23);
			cmd->exit = 1;
			if (home != NULL)
				free(home);
		}
		else
		{
			chdir(home);
			free(home);
			getcwd(home_value, sizeof(home_value));
			home = ft_strjoin("PWD=", home);
			update_new_and_oldpwd_to_env(home, env, 1);
			free(home);
		}
	}
	ft_cd_with_option(cmd, env);
}
