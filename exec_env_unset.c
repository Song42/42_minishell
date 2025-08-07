/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_env_unset.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 20:55:36 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:50:02 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_env(char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		if (ft_strchr(env[i], '='))
			printf("%s\n", env[i]);
		i++;
	}
}

int	check_valid_identifier(char *str, int flag)
{
	int	i;

	i = 0;
	if (ft_strlen(str) == 0 || ft_isdigit(str[0]))
		return (0);
	while (str[i])
	{
		if (flag == 1 && str[i] == '=' && i > 0)
			return (1);
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	ft_unset_norminette(t_data *cmd)
{
	if (!cmd->option[0])
	{
		write(STDERR, "unset: : invalid parameter name\n", 32);
		cmd->exit = 1;
	}
}

void	ft_unset(t_data *cmd, char **env)
{
	int	i;
	int	j;
	int	idx_key;

	i = -1;
	ft_unset_norminette(cmd);
	while (cmd->option[++i])
	{
		idx_key = get_idx_of_key_from_env(cmd->option[i], env);
		if (!check_valid_identifier(cmd->option[i], 0))
		{
			write(STDERR, "bash: unset: not a valid identifier\n", 36);
			cmd->exit = 1;
		}
		else if (idx_key != -1 && ft_strcmp(cmd->option[i], "_"))
		{
			free(env[idx_key]);
			j = idx_key - 1;
			while (env[++j])
				env[j] = env[j + 1];
		}
	}
}
