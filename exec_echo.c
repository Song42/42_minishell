/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_echo.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 20:55:20 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:49:56 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_n_in_str(char c, char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] != c)
			return (0);
		i++;
	}
	return (1);
}

void	ft_echo(t_data *cmd)
{
	int	option_n;
	int	i;

	i = 0;
	option_n = 0;
	while (cmd->option[i] != NULL && cmd->option[i][0] == '-'
			&& check_n_in_str('n', cmd->option[i] + 1))
	{
		option_n = 1;
		i++;
	}
	while (cmd->option[i])
	{
		printf("%s", cmd->option[i]);
		if (cmd->option[i + 1])
			printf(" ");
		i++;
	}
	if (!option_n)
		printf("\n");
	cmd->exit = 0;
}
