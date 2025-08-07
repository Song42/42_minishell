/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 21:01:40 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:51:10 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*cut_value_from_env(char *key, char **env)
{
	int		i;
	int		position_of_equal;
	char	*key_str;

	i = 0;
	while (env[i])
	{
		position_of_equal = ft_find_c(env[i], '=', 0, -1) - env[i];
		if (position_of_equal < 0)
			position_of_equal = ft_strlen(env[i]);
		key_str = ft_substr(env[i], 0, position_of_equal);
		if (ft_strcmp(key_str, key) == 0)
		{
			free(key_str);
			if (position_of_equal >= 0)
				return (ft_substr(env[i], position_of_equal + 1,
						ft_strlen(env[i])));
			return (ft_strdup(""));
		}
		free(key_str);
		i++;
	}
	return (ft_strdup(""));
}

int	key_to_value(char *key, char **env, char **new_rdline, int *idx[3])
{
	char	*value;
	char	*rdline_tmp[3];
	int		size[2];

	if (ft_strcmp(key, "?") == 0)
		value = ft_itoa(g_exit_status);
	else
		value = cut_value_from_env(key, env);
	rdline_tmp[1] = ft_substr(*new_rdline, 0, *idx[2]);
	rdline_tmp[2] = ft_substr(*new_rdline, *idx[2] + ft_strlen(key) + 1,
			ft_strlen(*new_rdline));
	size[0] = ft_strlen(*new_rdline);
	rdline_tmp[0] = ft_strjoin(rdline_tmp[1], value);
	free(*new_rdline);
	*new_rdline = ft_strjoin(rdline_tmp[0], rdline_tmp[2]);
	free(rdline_tmp[0]);
	size[1] = ft_strlen(*new_rdline);
	*idx[1] += size[1] - size[0];
	free(rdline_tmp[1]);
	free(rdline_tmp[2]);
	size[0] = ft_strlen(value);
	free(value);
	return (size[0]);
}

void	handle_dollar_sign(char **line, int idx[2], char **env)
{
	char	*key;
	int		idx_dollar;
	int		i;
	int		len_of_key;

	idx_dollar = idx[0];
	len_of_key = 0;
	while (ft_find_c(*line, '$', idx_dollar + len_of_key, idx[1]))
	{
		idx_dollar = ft_find_c(*line, '$',
				idx_dollar + len_of_key, idx[1]) - *line;
		if (idx_dollar < 0)
			break ;
		i = idx_dollar;
		key = (char *)ft_calloc(idx[1] - idx[0] + 2, sizeof(char));
		while (++i < idx[1] && (ft_isalnum((*line)[i]) || (*line)[i] == '_'))
			key[i - (idx_dollar + 1)] = (*line)[i];
		if ((*line)[idx_dollar + 1] == '?')
			key[0] = '?';
		len_of_key = 1;
		if (ft_strlen(key))
			len_of_key = key_to_value(key, env, line,
					(int*[3]){&idx[0], &idx[1], &idx_dollar});
		free(key);
	}
}
