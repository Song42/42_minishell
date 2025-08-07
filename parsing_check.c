/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_check.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 21:00:43 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:51:21 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_space(char c)
{
	if (c == ' ')
		return (1);
	return (0);
}

void	exit_minishell(void)
{
	ft_putstr_fd("exit\n", STDOUT);
	exit(0);
}

int	check_valid_input(char *str)
{
	int	i;

	i = 0;
	if (str == NULL)
		exit_minishell();
	if ((str && str[0] == 0) || ft_strlen(str) == 0)
		return (1);
	while (str[i])
	{
		if (ft_strlen(str) == 1 && is_space(str[0]))
			return (1);
		if (is_space(str[i]))
		{
			if (str[i + 1] && (is_space(str[i + 1])))
			{
				i++;
				continue ;
			}
			if (str[i + 1] && !is_space(str[i + 1]))
				return (0);
			return (1);
		}
		return (0);
	}
	return (1);
}
