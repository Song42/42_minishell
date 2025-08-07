/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/23 20:53:29 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 13:48:11 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <readline/readline.h>
# include <readline/history.h>
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <string.h>
# include <signal.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <sys/errno.h>
# include <limits.h>
# include "libft/libft.h"

# define STDIN		0
# define STDOUT		1
# define STDERR		2

# define _SPACE		26
# define _REDIR_L	29
# define _REDIR_R	30
# define _PIPE		31

extern int	g_exit_status;

typedef enum e_operator
{
	NONE,
	IN,
	OUT,
	HEREDOC,
	APPEND
}	t_operator;

typedef struct s_redir
{
	t_operator	op;
	char		*file;
}	t_redir;

typedef struct s_data
{
	char		*command;
	char		**option;
	t_redir		**redir;
	int			pid;
	int			exit;
}	t_data;

/*main.c*/
void		err_msg_arg(char **argv);
void		minishell_header(void);
void		env_arr_init(char ***env);
int			minishell_main(char **env);
int			main(int argc, char **argv, char **env);
/*parsing_check.c*/
int			is_space(char c);
void		exit_minishell(void);
int			check_valid_input(char *str);
/*parsing_err_redir.c*/
int			err_redir_many(const char *rdline);
int			err_redir_two_rev(const char *rdline);
int			is_pipe(char c);
int			err_redir_right_empty(const char *rdline);
/*parsing_err_pipe.c*/
int			err_pipe_two(const char *rdline);
int			err_pipe_first(const char *rdline);
int			err_pipe_empty_or_last(const char *rdline, int *i);
/*parsing_err_etc.c*/
int			err_backslash(const char *rdline);
int			err_semicolon(const char *rdline);
int			err_quote_print(char quote);
int			err_quotes(const char *rdline);
/*parsing_1.c*/
void		quote_pass(const char *rdline, int *idx);
int			parsing_err(const char *rdline);
char		*make_new_rdline(const char *rdline, char **env);
t_data		**parsing(const char *rdline, char **env);
/*parsing_2.c*/
char		*cut_value_from_env(char *key, char **env);
int			key_to_value(char *key, char **env, char **new_rdline,
				int *idx[3]);
void		handle_dollar_sign(char **rdline, int idx[2], char **env);
/*parsing_3.c*/
void		find_a_pair_of_quotes(char *new_rdline, int idx[2], char *quote);
char		convert_operator_sign(char c);
void		remove_the_quotes(char *new_rdline, int idx[2], char quote);
/*parsing_4.c*/
t_operator	edir_type(char *s, int *re_i);
void		save_redir_info_and_cut_str(t_data *cmd, char *s);
void		save_info_to_data_struct(t_data *cmd, char *line_in_cmd);
void		do_replace(char *str);
void		replace_converted_operator_sign(t_data *cmd);
/*execute_1.c*/
int			cmd_name(t_data *cmd, char *str);
void		execute_command(t_data *cmd, char ***env);
void		ft_waitpid(t_data **cmd);
void		exec_cmd(t_data **cmd, char ***env);
/*execute2.c*/
int			builtin_cmd(t_data *cmd);
char		*append_path_to_command(t_data *cmd, char **env);
void		execute_non_builtin_cmd(t_data *cmd, char *path_and_command,
				char **env);
void		non_builtin_cmd(t_data *cmd, char **env);
/*execute_handle.c*/
void		handle_pipe(int (**pipe)[2], t_data **cmd, int flag);
void		handle_fd(int fd[2], int pid, int flag);
int			set_fd_for_redir(int *fd_in, int *fd_out, t_redir *redir,
				t_data *cmd);
int			handle_redir(t_data *cmd);
/*execute_heredoc.c*/
int			heredoc_file(char **heredoc_file);
void		heredoc_write(int fd_heredoc, char *delimiter);
void		heredoc_handle(t_data **cmd);
/*execute_builtin_echo*/
int			check_n_in_str(char c, char *str);
void		ft_echo(t_data *cmd);
/*execute_builtin_env_unset*/
void		ft_env(char **env);
int			check_valid_identifier(char *str, int flag);
void		ft_unset_norminette(t_data *cmd);
void		ft_unset(t_data *cmd, char **env);
/*execute_builtin_export*/
void		ft_swap(void *a, void *b, size_t len);
char		*ft_strchr_end(const char *s, int c);
void		print_list_export(char **env);
void		ft_export(t_data *data, char ***env);
/*execute_builtin_cd*/
int			get_idx_of_key_from_env(char *key, char **env);
void		add_key_to_env(char *key, char ***env);
void		update_new_and_oldpwd_to_env(char *home, char ***env, int flag);
void		ft_cd_with_option(t_data *cmd, char ***env);
void		ft_cd(t_data *data, char ***env);
/*execute_builtin_pwd_exit*/
void		ft_pwd(void);
int			is_numeric(char c);
long double	ft_atolong(const char *str);
void		ft_exit(t_data *cmd);
/*signal.c*/
void		signal_handler(int signo);
void		ft_signal(void);
/*lib_util.c*/
void		*ft_realloc(void *old_ptr, size_t old_len, size_t new_len);
char		*ft_find_c(char *str, char c, int start, int stop);
void		remove_char_from_str(char *str, int idx);
void		cut_str(char *str, int start, int interval);
char		*ft_strappend(char **str, char *append);
/*free.c*/
void		free_2d_arr(void **arr);
void		free_cmd(t_data **cmd);

#endif
