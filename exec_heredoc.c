/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 20:56:15 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:50:29 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	heredoc_file(char **heredoc_file)
{
	char	*new_file_for_heredoc;
	int		fd_heredoc;
	int		num_int;
	char	*num_char;

	num_int = 0;
	num_char = ft_itoa(num_int);
	new_file_for_heredoc = ft_strjoin("/tmp/.heredoc_file_", num_char);
	free(num_char);
	num_int++;
	while (access(new_file_for_heredoc, F_OK) == 0)
	{
		free(new_file_for_heredoc);
		num_char = ft_itoa(num_int);
		new_file_for_heredoc = ft_strjoin("/tmp/.heredoc_file_", num_char);
		free(num_char);
		num_int++;
	}
	fd_heredoc = open(new_file_for_heredoc, O_CREAT | O_WRONLY | O_TRUNC, 0664);
	free(*heredoc_file);
	*heredoc_file = ft_strdup(new_file_for_heredoc);
	free(new_file_for_heredoc);
	return (fd_heredoc);
}

void	heredoc_write(int fd_heredoc, char *delimiter)
{
	char	*line_heredoc;

	line_heredoc = readline("> ");
	if (line_heredoc != NULL)
	{
		while (ft_strcmp(line_heredoc, delimiter) != 0)
		{
			write(fd_heredoc, line_heredoc, ft_strlen(line_heredoc));
			write(fd_heredoc, "\n", 1);
			free(line_heredoc);
			line_heredoc = readline("> ");
			if (line_heredoc == NULL)
				break ;
		}
	}
	free(line_heredoc);
	close(fd_heredoc);
}

void	heredoc_handle(t_data **cmd)
{
	char	*delimiter;
	int		fd_heredoc;
	int		i;
	int		j;

	i = 0;
	while (cmd[i])
	{
		j = 0;
		while (cmd[i]->redir[j])
		{
			if (cmd[i]->redir[j]->op == HEREDOC)
			{
				delimiter = ft_strdup(cmd[i]->redir[j]->file);
				fd_heredoc = heredoc_file(&cmd[i]->redir[j]->file);
				heredoc_write(fd_heredoc, delimiter);
				free(delimiter);
			}
			j++;
		}
		i++;
	}
}
