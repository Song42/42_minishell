/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 21:02:17 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:51:56 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	*ft_realloc(void *old_ptr, size_t old_len, size_t new_len)
{
	char	*new_ptr;

	new_ptr = malloc(new_len);
	if (!new_ptr)
		return (NULL);
	ft_bzero(new_ptr, new_len);
	ft_memcpy(new_ptr, old_ptr, old_len);
	free(old_ptr);
	return (new_ptr);
}

char	*ft_find_c(char *str, char c, int start, int stop)
{
	int	i;

	i = start;
	while (stop == -1 || i < stop)
	{
		if (str[i] == c)
			return (&str[i]);
		if (!str[i])
			return (NULL);
		i++;
	}
	return (NULL);
}

void	remove_char_from_str(char *str, int idx)
{
	int	i;

	i = idx;
	while (str[i])
	{
		str[i] = str[i + 1];
		i++;
	}
}

void	cut_str(char *str, int start, int interval)
{
	int	i;

	i = start;
	while (str[i + interval])
	{
		str[i] = str[i + interval];
		i++;
	}
	str[i] = '\0';
}

char	*ft_strappend(char **str, char *append)
{
	int	old_len;
	int	i;

	old_len = ft_strlen(*str);
	*str = ft_realloc(*str, old_len + 1,
			ft_strlen(*str) + ft_strlen(append) + 1);
	i = 0;
	while (i < (int)ft_strlen(append))
	{
		(*str)[old_len + i] = append[i];
		i++;
	}
	return (*str);
}
