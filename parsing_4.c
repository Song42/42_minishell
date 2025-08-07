/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_4.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 21:01:54 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/23 21:01:55 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_operator	redir_type(char *s, int *re_i)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == '<' || s[i] == '>')
		{
			if (s[i + 1] == '<' || s[i + 1] == '>')
			{
				*re_i = i + 1;
				if (s[i] == '<')
					return (HEREDOC);
				else
					return (APPEND);
			}
			*re_i = i;
			if (s[i] == '<')
				return (IN);
			else
				return (OUT);
		}
		i++;
	}
	return (NONE);
}

void	save_redir_info_and_cut_str(t_data *cmd, char *s)
{
	int	re_i;
	int	i;
	int	j;
	int	sp_;

	cmd->redir = (t_redir **)ft_calloc(1, sizeof(t_redir *));
	i = 0;
	while (redir_type(s, &re_i) != NONE)
	{
		cmd->redir = (t_redir **)ft_realloc(cmd->redir,
				(i + 1) * sizeof(t_redir *), (i + 2) * sizeof(t_redir *));
		cmd->redir[i] = (t_redir *)ft_calloc(1, sizeof(t_redir));
		cmd->redir[i]->op = redir_type(s, &re_i);
		sp_ = 0;
		while (s[re_i + sp_ + 1] && is_space(s[re_i + sp_ + 1]))
			sp_++;
		j = 0;
		cmd->redir[i]->file = (char *)ft_calloc(ft_strlen(s), sizeof(char));
		while (s[re_i + sp_ + ++j] && (ft_isalnum(s[re_i + sp_ + j])
				|| s[re_i + sp_ + j] == '_' || s[re_i + sp_ + j] == '-'
				|| s[re_i + sp_ + j] == '.' || s[re_i + sp_ + j] == '/'))
			cmd->redir[i]->file[j - 1] = s[re_i + sp_ + j];
		j = (redir_type(s, &re_i) == HEREDOC || redir_type(s, &re_i) == APPEND);
		cut_str(s, re_i - j, 1 + j + sp_ + ft_strlen(cmd->redir[i++]->file));
	}
}

void	save_info_to_data_struct(t_data *cmd, char *line_in_cmd)
{
	char	**split_line_in_cmd;
	int		num_of_option;
	int		j;

	split_line_in_cmd = ft_split(line_in_cmd, ' ');
	cmd->command = ft_strdup(split_line_in_cmd[0]);
	cmd->pid = -1;
	cmd->exit = 0;
	j = 1;
	num_of_option = 0;
	while (split_line_in_cmd[0] && split_line_in_cmd[num_of_option + j])
		num_of_option++;
	cmd->option = (char **)ft_calloc(num_of_option + 1, sizeof(char *));
	cmd->option[0] = NULL;
	if (num_of_option == 0)
		return (free_2d_arr((void **)split_line_in_cmd));
	j--;
	while (split_line_in_cmd[++j])
		cmd->option[j - 1] = ft_strdup(split_line_in_cmd[j]);
	free_2d_arr((void **)split_line_in_cmd);
}

void	do_replace(char *str)
{
	int	i;

	i = 0;
	if (str)
	{
		while (str[i])
		{
			if (str[i] == _SPACE)
				str[i] = ' ';
			if (str[i] == _REDIR_L)
				str[i] = '<';
			if (str[i] == _REDIR_R)
				str[i] = '>';
			if (str[i] == _PIPE)
				str[i] = '|';
			i++;
		}
	}
}

void	replace_converted_operator_sign(t_data *cmd)
{
	int	i;

	do_replace(cmd->command);
	i = 0;
	while (cmd->option[i])
	{
		do_replace(cmd->option[i]);
		i++;
	}
}
