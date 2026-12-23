/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:02:30 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:02:32 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_env(t_all *all)
{
	t_env	*tmp;

	if (!all->env)
		return (-1);
	tmp = all->env;
	while (tmp)
	{
		if (tmp->value && tmp->value[0] == '=' && !tmp->value[1])
			printf("%s=\n", tmp->key);
		else if (tmp->value)
			printf("%s=%s\n", tmp->key, tmp->value);
		tmp = tmp->next;
	}
	return (1);
}
