/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 20:58:36 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:51:00 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	err_msg_arg(char **argv)
{
	if (argv[1][0])
	{
		write(STDERR, "ERROR: invalid argument", 23);
		write(STDERR, ": Too many arguments\n", 21);
		write(STDERR, "(execute command: ./minishell)\n", 31);
		exit(1);
	}
}

void	env_arr_init(char ***env)
{
	int		i;
	char	**env_arr;

	i = 0;
	env_arr = ft_calloc(1, sizeof(char *));
	while ((*env)[i])
	{
		env_arr = ft_realloc(env_arr, (i + 1) * sizeof(char *),
				(i + 2) * sizeof(char *));
		env_arr[i] = ft_strdup((*env)[i]);
		i++;
	}
	*env = env_arr;
}

int	minishell_main(char **env)
{
	char	*rdline;
	t_data	**cmd;

	env_arr_init(&env);
	while (1)
	{
		ft_signal();
		rdline = readline("minishell$ ");
		if (!check_valid_input(rdline))
		{
			add_history(rdline);
			cmd = parsing(rdline, env);
			if (cmd)
			{
				exec_cmd(cmd, &env);
				free_cmd(cmd);
			}
		}
		free(rdline);
	}
	free_2d_arr((void **)env);
	return (0);
}

int	main(int argc, char **argv, char **env)
{
	if (argc == 1)
		minishell_main(env);
	else
		err_msg_arg(argv);
	return (0);
}
