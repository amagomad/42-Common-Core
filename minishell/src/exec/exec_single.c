/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_single.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:03:14 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:03:15 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	run_parent_process(t_all *all, pid_t pid)
{
	int	status;

	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		all->exit_code = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
		all->exit_code = 128 + WTERMSIG(status);
}

bool	handle_non_builtin(t_all *all)
{
	char	*cmd_path;
	char	**env_array;
	pid_t	pid;

	if (!setup_cmd_path_env(all, &cmd_path, &env_array))
		return (false);
	pid = fork();
	signal(SIGINT, SIG_IGN);
	if (pid < 0)
	{
		exit_error(all, "fork", "error");
		handle_tabs(env_array, cmd_path);
		return (false);
	}
	if (pid == 0)
		run_child_process(all, cmd_path, env_array);
	else
		run_parent_process(all, pid);
	signal(SIGINT, handle_sigint);
	handle_tabs(env_array, cmd_path);
	return (true);
}

bool	exec_single(t_all *all)
{
	if (!all->cmd->args || !all->cmd->args[0])
	{
		if (!handle_redirections(all->cmd, all->env, all->exit_code))
			return (false);
		return (true);
	}
	if (is_builtin(all->cmd->args[0]))
		return (handle_builtin(all));
	return (handle_non_builtin(all));
}
