/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:03:27 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:03:31 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*cmd_exec_prep(t_all *all, t_cmd *cmd, char ***env_array)
{
	char	*cmd_path;

	cmd_path = NULL;
	*env_array = env_to_array(all);
	if (cmd->args && cmd->args[0] && !is_builtin(cmd->args[0]))
		cmd_path = find_command_path(cmd->args[0], all->env);
	return (cmd_path);
}

bool	exec(t_all *all)
{
	int		count;
	t_cmd	*tmp;

	if (!all || !all->cmd)
		return (false);
	count = 0;
	tmp = all->cmd;
	while (tmp)
	{
		tmp = tmp->next;
		count++;
	}
	if (count == 0)
		return (false);
	else if (count > 1)
		return (exec_pipeline(all, count));
	return (exec_single(all));
}
