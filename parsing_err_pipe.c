/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_err_pipe.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 21:01:12 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:51:29 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	err_pipe_two(const char *rdline)
{
	int	i;

	i = 0;
	while (rdline[i] && rdline[i] != '\'' && rdline[i] != '\"')
	{
		if (rdline[i] == '|')
		{
			if (rdline[i + 1] && rdline[i + 1] == '|')
			{
				ft_putstr_fd("bash: syntax error near ", STDERR);
				ft_putstr_fd("unexpected token '||'\n", STDERR);
				return (1);
			}
		}
		i++;
	}
	return (0);
}

int	err_pipe_first(const char *rdline)
{
	int	i;

	i = 0;
	while (rdline[i] && rdline[i] == ' ')
		i++;
	if (rdline[i] && rdline[i] == '|')
	{
		ft_putstr_fd("bash: syntax error near ", STDERR);
		ft_putstr_fd("unexpected token '|'\n", STDERR);
		return (1);
	}
	return (0);
}

int	err_pipe_empty_or_last(const char *rdline, int *i)
{
	while (rdline[*i] && rdline[*i] != '\'' && rdline[*i] != '\"')
	{
		if (rdline[*i] == '|')
		{
			(*i)++;
			while (rdline[*i] == ' ')
				(*i)++;
			if (rdline[*i] == '|' || rdline[*i] == '\0')
			{
				ft_putstr_fd("bash: syntax error near ", STDERR);
				ft_putstr_fd("unexpected token '|'\n", STDERR);
				return (1);
			}
		}
		(*i)++;
	}
	(*i)--;
	return (0);
}
