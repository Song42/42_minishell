/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_err.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 21:01:22 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:51:26 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	err_backslash(const char *rdline)
{
	int	i;

	i = 0;
	while (rdline[i] && rdline[i] != '\'' && rdline[i] != '"')
	{
		if (rdline[i] == '\\')
		{
			printf("err_backslash\n");
			ft_putstr_fd("bash: syntax error near ", STDERR);
			ft_putstr_fd("unexpected token '\\'\n", STDERR);
			return (1);
		}
		i++;
	}
	return (0);
}

int	err_semicolon(const char *rdline)
{
	int	i;

	i = 0;
	while (rdline[i] && rdline[i] != '\'' && rdline[i] != '"')
	{
		if (rdline[i] == ';')
		{
			printf("err_semicolon\n");
			ft_putstr_fd("bash: syntax error near ", STDERR);
			ft_putstr_fd("unexpected token ';'\n", STDERR);
			return (1);
		}
		i++;
	}
	return (0);
}

int	err_quote_print(char quote)
{
	printf("err_quote_print\n");
	if (quote == '\'')
		ft_putstr_fd("bash: syntax error '\''\n", STDERR);
	else if (quote == '\"')
		ft_putstr_fd("bash: syntax error '\"'\n", STDERR);
	return (1);
}

int	err_quotes(const char *rdline)
{
	int		i;
	char	quote;

	i = 0;
	while (rdline[i])
	{
		if (rdline[i] == '\'' || rdline[i] == '\"')
		{
			quote = rdline[i];
			i++;
			if (rdline[i] == '\0')
				return (err_quote_print(quote));
			while (rdline[i])
			{
				if (rdline[i] == quote)
					break ;
				if (rdline[i + 1] == '\0')
					return (err_quote_print(quote));
				i++;
			}
		}
		i++;
	}
	return (0);
}
