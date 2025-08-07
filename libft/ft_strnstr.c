/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: schaehun <schaehun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/24 02:11:15 by schaehun          #+#    #+#             */
/*   Updated: 2023/01/24 02:11:15 by schaehun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *src, const char *find, size_t length)
{
	size_t	i;
	size_t	j;

	if (find[0] == 0)
		return ((char *)src);
	i = 0;
	while (src[i] && i < length)
	{
		j = 0;
		while (src[i + j] == find[j] && i + j < length)
		{
			j++;
			if (find[j] == 0)
				return ((char *)src + i);
		}
		i++;
	}
	return (0);
}
