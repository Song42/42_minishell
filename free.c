/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 20:56:18 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:50:53 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_2d_arr(void **arr)
{
	int	i;

	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

void	free_cmd(t_data **cmd)
{
	int	i;
	int	j;

	i = 0;
	while (cmd[i])
	{
		if (cmd[i]->command)
			free(cmd[i]->command);
		free_2d_arr((void **)cmd[i]->option);
		j = 0;
		while (cmd[i]->redir && cmd[i]->redir[j])
		{
			free(cmd[i]->redir[j]->file);
			free(cmd[i]->redir[j]);
			j++;
		}
		free(cmd[i]->redir);
		free(cmd[i]);
		i++;
	}
	free(cmd);
}
