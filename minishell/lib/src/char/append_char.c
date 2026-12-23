/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   append_char.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/26 19:48:39 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/26 19:49:12 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/char.h"

char	*append_char(char *old_str, char c)
{
	int		len;
	char	*new_str;
	int		i;

	i = 0;
	len = 0;
	if (old_str)
		len = ft_strlen(old_str);
	new_str = malloc(len + 2);
	if (!new_str)
		return (NULL);
	while (old_str && old_str[i])
	{
		new_str[i] = old_str[i];
		i++;
	}
	new_str[i++] = c;
	new_str[i] = '\0';
	if (old_str)
		free(old_str);
	return (new_str);
}
