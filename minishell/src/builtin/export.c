/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:02:39 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:02:40 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	export_no_args(t_all *all)
{
	t_env	**array;
	int		size;

	array = env_to_struct_array(all->env, &size);
	if (array)
	{
		sort_env_array(array, size);
		print_exported(array, size);
		free(array);
	}
}

int	ft_export(t_all *all)
{
	char	*key;
	char	*value;
	int		i;

	i = 1;
	if (!all->cmd->args[1])
	{
		export_no_args(all);
		return (0);
	}
	while (all->cmd->args[i])
	{
		key = get_env_key(all->cmd->args[i]);
		value = get_env_value2(all->cmd->args[i]);
		add_or_update_env(&all->env, key, value);
		free(key);
		free(value);
		i++;
		if (!all->cmd->args[i])
			break ;
	}
	return (0);
}
