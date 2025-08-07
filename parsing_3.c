/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_3.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 21:01:48 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/23 21:01:49 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	find_a_pair_of_quotes(char *new_rdline, int idx[2], char *quote)
{
	int	i;

	i = idx[1];
	while (new_rdline[i])
	{
		if (new_rdline[i] == '\'' || new_rdline[i] == '"')
		{
			idx[0] = i;
			*quote = new_rdline[i];
			break ;
		}
		i++;
	}
	i = idx[0] + 1;
	while (new_rdline[i])
	{
		if (new_rdline[i] == *quote)
		{
			idx[1] = i;
			break ;
		}
		i++;
	}
}

char	convert_operator_sign(char c)
{
	if (c == ' ')
		return (_SPACE);
	if (c == '<')
		return (_REDIR_L);
	if (c == '>')
		return (_REDIR_R);
	if (c == '|')
		return (_PIPE);
	return (c);
}

void	remove_the_quotes(char *new_rdline, int idx[2], char quote)
{
	int	i;

	i = idx[0] - 1;
	while (++i <= idx[1])
	{
		if (new_rdline[i] == '$' && new_rdline[i + 1] == quote)
		{
			remove_char_from_str(new_rdline, i);
			idx[1]--;
			i--;
		}
		if (new_rdline[i] == quote)
		{
			remove_char_from_str(new_rdline, i);
			idx[1]--;
			i--;
		}
		else
			new_rdline[i] = convert_operator_sign(new_rdline[i]);
	}
}
