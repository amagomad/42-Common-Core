/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtins.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:02:51 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:02:53 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	is_builtin(char *cmd)
{
	if (!cmd)
		return (false);
	if (ft_strcmp("echo", cmd) == 0 || ft_strcmp("cd", cmd) == 0
		|| ft_strcmp("pwd", cmd) == 0 || ft_strcmp("export", cmd) == 0
		|| ft_strcmp("unset", cmd) == 0 || ft_strcmp("env", cmd) == 0
		|| ft_strcmp("exit", cmd) == 0)
		return (true);
	return (false);
}

bool	builtin_exec(t_all *all)
{
	if (ft_strcmp("echo", all->cmd->args[0]) == 0)
		all->exit_code = ft_echo(&all);
	else if (ft_strcmp("env", all->cmd->args[0]) == 0)
		all->exit_code = ft_env(all);
	else if (ft_strcmp("cd", all->cmd->args[0]) == 0)
		all->exit_code = ft_cd(all);
	else if (ft_strcmp("export", all->cmd->args[0]) == 0)
		all->exit_code = ft_export(all);
	else if (ft_strcmp("pwd", all->cmd->args[0]) == 0)
		all->exit_code = ft_pwd();
	else if (ft_strcmp("unset", all->cmd->args[0]) == 0)
		all->exit_code = ft_unset(all);
	else if (ft_strcmp("exit", all->cmd->args[0]) == 0)
		ft_exit(all);
	else
		return (false);
	return (true);
}
