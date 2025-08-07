/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pwd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 20:56:06 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:50:35 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_pwd(void)
{
	char	buf[1024];

	getcwd(buf, sizeof(buf));
	if (errno == ERANGE)
	{
		write(STDERR, "pwd: cannot access directory: ", 30);
		write(STDERR, "No such file or directory\n", 26);
	}
	else
		printf("%s\n", buf);
}

int	is_numeric(char c)
{
	if (48 <= c && c <= 57)
		return (c);
	return (0);
}

long double	ft_atolong(const char *str)
{
	int			i;
	int			sign;
	long double	nb;

	i = 0;
	nb = 0;
	sign = 1;
	while (str[i] == ' ')
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign *= -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		nb = nb * 10 + str[i] - '0';
		i++;
	}
	return (sign * nb);
}
