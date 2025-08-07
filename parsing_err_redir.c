/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_err_redir.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 21:01:03 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:51:36 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	err_redir_many(const char *rdline)
{
	int	i;

	i = 0;
	while (rdline[i++] && rdline[i] != '\'' && rdline[i] != '"')
	{
		if (rdline[i] == '<' || rdline[i] == '>')
		{
			if (rdline[i + 1]
				&& (rdline[i + 1] == '<' || rdline[i + 1] == '>'))
			{
				if (rdline[i + 2] && (rdline[i + 2] == '<'
						|| rdline[i + 2] == '>'))
				{
					ft_putstr_fd("bash: syntax error near ",
						STDERR);
					ft_putstr_fd("unexpected token '",
						STDERR);
					write(STDERR, &rdline[i + 2], 1);
					write(STDERR, "'\n", 2);
					return (1);
				}
			}
		}
	}
	return (0);
}

int	err_redir_two_rev(const char *rdline)
{
	int	i;

	i = 0;
	while (rdline[i++] && rdline[i] != '\'' && rdline[i] != '"')
	{
		if (rdline[i] == '<')
		{
			if (rdline[i + 1] && rdline[i + 1] == '>')
			{
				ft_putstr_fd("bash: syntax error near ", STDERR);
				ft_putstr_fd("unexpected token '>'\n", STDERR);
				return (1);
			}
		}
		else if (rdline[i] == '>')
		{
			if (rdline[i + 1] && rdline[i + 1] == '<')
			{
				ft_putstr_fd("bash: syntax error near ", STDERR);
				ft_putstr_fd("unexpected token '<'\n", STDERR);
				return (1);
			}
		}
	}
	return (0);
}

int	is_pipe(char c)
{
	if (c == '|')
		return (1);
	return (0);
}

int	err_redir_right_empty(const char *rdline)
{
	int	i;

	i = 0;
	while (rdline[i] && rdline[i] != '\'' && rdline[i] != '"')
	{
		if (rdline[i] == '<' || rdline[i] == '>')
		{
			if (rdline[i + 1]
				&& (rdline[i + 1] == '<' || rdline[i + 1] == '>'))
				i++;
			i++;
			while (rdline[i] == ' ')
				i++;
			if (is_pipe(rdline[i]) || rdline[i] == '\0')
			{
				ft_putstr_fd("bash: syntax error near ", STDERR);
				ft_putstr_fd("unexpected token 'newline'\n",
					STDERR);
				return (1);
			}
		}
		i++;
	}
	return (0);
}
