/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 21:01:33 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:51:05 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	quote_pass(const char *rdline, int *idx)
{
	char	quote;

	if ((rdline[*idx] == '\'' || rdline[*idx] == '"'))
	{
		quote = rdline[*idx];
		while (rdline[*idx] != '\'' || rdline[*idx] != '"')
		{
			(*idx)++;
			if (rdline[*idx] == quote)
				break ;
		}
		(*idx)++;
	}
}

int	parsing_err(const char *rdline)
{
	int	idx;

	if (err_quotes(rdline))
	{
		g_exit_status = 2;
		return (1);
	}
	idx = -1;
	while (rdline[++idx])
	{
		quote_pass(rdline, &idx);
		if (rdline[idx] != '\0' && (err_redir_many(rdline + idx)
				|| err_redir_two_rev(rdline + idx)
				|| err_redir_right_empty(rdline + idx)
				|| err_backslash(rdline + idx) || err_semicolon(rdline + idx)
				|| err_pipe_two(rdline + idx) || err_pipe_first(rdline + idx)
				|| err_pipe_empty_or_last(rdline, &idx)))
		{
			g_exit_status = 2;
			return (1);
		}
		if (rdline[idx] == '\0')
			break ;
	}
	return (0);
}

char	*make_new_rdline(const char *rdline, char **env)
{
	char	*new_rdline;
	int		idx[2];
	char	quote;

	new_rdline = ft_strdup(rdline);
	idx[0] = 0;
	while (ft_find_c(new_rdline, '\'', idx[0], -1))
	{
		idx[1] = ft_find_c(new_rdline, '\'', idx[0], -1) - new_rdline + 1;
		handle_dollar_sign(&new_rdline, idx, env);
		idx[0] = ft_find_c(new_rdline, '\'', idx[1], -1) - new_rdline + 1;
		if (idx[0] < 0)
			idx[0] = idx[1];
	}
	idx[1] = ft_strlen(new_rdline);
	handle_dollar_sign(&new_rdline, idx, env);
	idx[1] = 0;
	while (ft_find_c(new_rdline, '\'', idx[1], -1)
		|| ft_find_c(new_rdline, '"', idx[1], -1))
	{
		find_a_pair_of_quotes(new_rdline, idx, &quote);
		remove_the_quotes(new_rdline, idx, quote);
		idx[1]++;
	}
	return (new_rdline);
}

t_data	**parsing(const char *rdline, char **env)
{
	t_data	**cmd;
	char	**split_rdline_pipe;
	char	*new_rdline;
	int		i;

	if (parsing_err(rdline))
		return (NULL);
	new_rdline = make_new_rdline(rdline, env);
	g_exit_status = 0;
	split_rdline_pipe = ft_split(new_rdline, '|');
	free(new_rdline);
	cmd = NULL;
	i = -1;
	while (split_rdline_pipe[++i])
	{
		cmd = ft_realloc(cmd, (i + 1) * sizeof(t_data *),
				(i + 2) * sizeof(t_data *));
		cmd[i] = (t_data *)ft_calloc(1, sizeof(t_data));
		save_redir_info_and_cut_str(cmd[i], split_rdline_pipe[i]);
		save_info_to_data_struct(cmd[i], split_rdline_pipe[i]);
		replace_converted_operator_sign(cmd[i]);
	}
	free_2d_arr((void **)split_rdline_pipe);
	return (cmd);
}
