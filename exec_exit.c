/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_exit.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/24 00:25:35 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 00:26:09 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_exit(t_data *cmd)
{
	int	i;

	if (cmd->pid == -1)
		write(STDOUT, "exit\n", 5);
	i = 0;
	if (cmd->option[0] == NULL)
		exit(0);
	while (cmd->option[0][i++])
	{
		if ((21 <= cmd->option[0][1] && cmd->option[0][1] <= 47)
			|| (58 <= cmd->option[0][1] && cmd->option[0][1] <= 126)
			|| ft_atolong(cmd->option[0]) > LONG_MAX
			|| ft_atolong(cmd->option[0]) < LONG_MIN)
		{
			write(STDERR, "bash: exit: numeric argument required\n", 38);
			exit(2);
		}
	}
	if (cmd->option[1])
	{
		write(STDERR, "bash: exit: too many arguments\n", 31);
		cmd->exit = 1;
		return ;
	}
	exit((long)ft_atolong(cmd->option[0]));
}
