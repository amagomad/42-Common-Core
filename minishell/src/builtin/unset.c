/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:02:46 by amagomad          #+#    #+#             */
/*   Updated: 2025/02/27 18:30:40 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	free_env(t_env *env)
{
	free(env->key);
	free(env->value);
	free(env);
}

static void	remove_env(t_all *all, char *arg)
{
	t_env	*prev;
	t_env	*current;
	t_env	*tmp;

	prev = NULL;
	current = all->env;
	while (current)
	{
		if (current->key && ft_strcmp(current->key, arg) == 0)
		{
			tmp = current->next;
			if (prev)
				prev->next = tmp;
			else
				all->env = tmp;
			free_env(current);
			current = tmp;
		}
		else
		{
			prev = current;
			current = current->next;
		}
	}
}

int	ft_unset(t_all *all)
{
	int	i;

	i = 1;
	if (!all->env || !all->cmd || !all->cmd->args || !all->cmd->args[1])
		return (0);
	while (all->cmd->args[i])
	{
		remove_env(all, all->cmd->args[i]);
		i++;
	}
	return (0);
}
