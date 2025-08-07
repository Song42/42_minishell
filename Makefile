# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/01/23 20:51:59 by schaehun          #+#    #+#              #
#    Updated: 2023/01/24 14:33:49 by schaehun         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell

CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

LIBFT_DIR = ./libft
LIBFT_NAME = libft.a
LIBFT = $(addprefix $(LIBFT_DIR)/, $(LIBFT_NAME))

FILES =	main \
		parsing_check \
		parsing_err_redir \
		parsing_err_pipe \
		parsing_err \
		parsing_1 \
		parsing_2 \
		parsing_3 \
		parsing_4 \
		exec_command \
		exec_system_command \
		exec_handle \
		exec_heredoc \
		exec_echo \
		exec_env_unset \
		exec_export \
		exec_cd \
		exec_pwd \
		exec_exit \
		signal \
		util \
		free

SRCS = $(addsuffix .c, $(FILES))
OBJS = $(addsuffix .o, $(FILES))

.c.o: $(SRCS) $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

all: $(LIBFT_NAME) $(NAME)

$(LIBFT_NAME):
	make -C $(LIBFT_DIR)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $^ -o $@ -lreadline

clean:
	make clean -C $(LIBFT_DIR)
	$(RM) $(OBJS)

fclean: clean
	make fclean -C $(LIBFT_DIR)
	$(RM) $(NAME)

re: fclean all

.PHONY : all clean fclean re
