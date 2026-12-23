/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_single_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:03:10 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:03:12 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	setup_cmd_path_env(t_all *all, char **cmd_path, char ***env_array)
{
	*cmd_path = find_command_path(all->cmd->args[0], all->env);
	if (!(*cmd_path))
	{
		exit_error(all, all->cmd->args[0], "command not found");
		all->exit_code = 127;
		return (false);
	}
	*env_array = env_to_array(all);
	if (!(*env_array))
	{
		free(*cmd_path);
		return (false);
	}
	return (true);
}

void	run_child_process(t_all *all, char *cmd_path, char **env_array)
{
	default_child_signals();
	if (!handle_redirections(all->cmd, all->env, all->exit_code))
		exit(all->exit_code);
	if (all->cmd->infile > 0)
	{
		dup2(all->cmd->infile, STDIN_FILENO);
		close(all->cmd->infile);
	}
	if (all->cmd->outfile > 0)
	{
		dup2(all->cmd->outfile, STDOUT_FILENO);
		close(all->cmd->outfile);
	}
	execve(cmd_path, all->cmd->args, env_array);
	if (all->cmd->args[0][0] == '.' && all->cmd->args[0][1] == '/')
	{
		exit_error(all, all->cmd->args[0], "Permission Denied");
		exit(126);
	}
	exit_error(all, all->cmd->args[0], "command not found");
	exit(127);
}
