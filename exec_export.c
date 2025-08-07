/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_export.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 20:55:58 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:50:13 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_swap(void *a, void *b, size_t len)
{
	unsigned char	*p;
	unsigned char	*q;
	unsigned char	tmp;
	size_t			i;

	p = a;
	q = b;
	i = 0;
	while (i < len)
	{
		tmp = p[i];
		p[i] = q[i];
		q[i] = tmp;
		i++;
	}
}

char	*ft_strchr_end(const char *s, int c)
{
	while (1)
	{
		if (*s == (char)c || !*s)
			return ((char *)s);
		s++;
	}
}

void	print_list_export(char **env)
{
	int		i[3];
	char	**c;

	c = (char **)ft_calloc(1, sizeof(char *));
	*i = -1;
	while (env[++*i])
	{
		c = ft_realloc(c, (*i + 1) * sizeof(char *), (*i + 2) * sizeof(char *));
		c[*i] = ft_strdup(env[*i]);
	}
	i[1] = 0;
	while (++i[1] < *i)
	{
		i[2] = i[1];
		while (++i[2] < *i)
			if (ft_strcmp(c[i[1]], c[i[2]]) < 0)
				ft_swap(&c[i[1]], &c[i[2]], sizeof(char *));
	}
	while (--i[1])
		printf("declare -x %.*s%c%c%s%c\n", (int)(ft_strchr_end(c[i[1]], '=')
				- c[i[1]]), c[i[1]], '=' * (!!ft_strchr(c[i[1]], '=')),
			'"' * (!!ft_strchr(c[i[1]], '=')), ft_strchr_end(c[i[1]], '=')
			+ !!ft_strchr(c[i[1]], '='), '"' * (!!ft_strchr(c[i[1]], '=')));
	free_2d_arr((void **)c);
}

void	ft_export(t_data *cmd, char ***env)
{
	int	i;
	int	idx_key;

	if (cmd->option[0] == NULL)
		return (print_list_export(*env));
	i = 0;
	while (cmd->option[i])
	{
		if (check_valid_identifier(cmd->option[i], 1))
		{
			idx_key = get_idx_of_key_from_env(cmd->option[i], *env);
			if (idx_key == -1)
				add_key_to_env(cmd->option[i], env);
			else if (ft_strchr(cmd->option[i], '='))
			{
				free((*env)[idx_key]);
				(*env)[idx_key] = ft_strdup(cmd->option[i]);
			}
		}
		else
			write(STDERR, "export: not a valid identifier\n", 31);
		i++;
	}
}
