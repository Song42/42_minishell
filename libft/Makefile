# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/01/24 00:08:43 by schaehun          #+#    #+#              #
#    Updated: 2023/01/24 02:08:12 by schaehun         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libft.a

CC = gcc
CFLAGS = -Wall -Wextra -Werror
AR = ar rcs
RM = rm -f

LIBFT = ft_atoi \
		ft_bzero \
		ft_calloc \
		ft_isalnum \
		ft_isalpha \
		ft_isascii \
		ft_isdigit \
		ft_isprint \
		ft_itoa \
		ft_memchr \
		ft_memcmp \
		ft_memcpy \
		ft_memmove \
		ft_memset \
		ft_putchar_fd \
		ft_putendl_fd \
		ft_putnbr_fd \
		ft_putstr_fd \
		ft_split \
		ft_strchr \
		ft_strcmp \
		ft_strdup \
		ft_striteri \
		ft_strjoin \
		ft_strlcat \
		ft_strlcpy \
		ft_strlen \
		ft_strmapi \
		ft_strncmp \
		ft_strnstr \
		ft_strrchr \
		ft_strtrim \
		ft_substr \
		ft_tolower \
		ft_toupper \
		ft_lstadd_back \
	  	ft_lstadd_front \
		ft_lstclear \
		ft_lstdelone \
		ft_lstiter \
	  	ft_lstlast \
		ft_lstmap \
	  	ft_lstnew \
		ft_lstsize \

HEADER = libft.h

LIBFT_SRCS = $(addsuffix .c, $(LIBFT))

LIBFT_OBJS = $(addsuffix .o, $(LIBFT))

.c.o: $(LIBFT_SRCS)
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(LIBFT_OBJS)
	$(AR) $@ $^

all: $(NAME)

clean:
	$(RM) $(LIBFT_OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
