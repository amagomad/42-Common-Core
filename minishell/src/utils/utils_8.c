/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_8.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:05:17 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:05:18 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*alloc_and_init_single_char(char c)
{
	char	*res;

	res = malloc(2);
	if (!res)
		return (NULL);
	res[0] = c;
	res[1] = 0;
	return (res);
}

char	*append_char_local(char *s, char c)
{
	char	*res;
	int		len;
	int		i;

	if (!s)
		return (alloc_and_init_single_char(c));
	len = ft_strlen(s);
	res = malloc(len + 2);
	if (!res)
	{
		free(s);
		return (NULL);
	}
	i = 0;
	while (i < len)
	{
		res[i] = s[i];
		i++;
	}
	res[i] = c;
	res[i + 1] = 0;
	free(s);
	return (res);
}
