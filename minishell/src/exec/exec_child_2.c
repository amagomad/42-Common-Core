/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_child_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:02:55 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:02:56 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	exec_builtin(t_all *all, int saved_stdout)
{
	builtin_exec(all);
	restore_stdout(saved_stdout);
	exit((all->exit_code));
}

static void	exec_external(t_all *all, t_cmd *cmd, t_execinfo info, int saved)
{
	execve(info.cmd_path, cmd->args, info.env_array);
	exit_error(all, cmd->args[0], "command not found");
	restore_stdout(saved);
	exit((127));
}

void	exec_child(t_all *all, t_cmd *cmd, t_execinfo info)
{
	int	saved_stdout;

	saved_stdout = -1;
	handle_pipe_input(&info);
	handle_pipe_output(&info);
	handle_infile(cmd);
	saved_stdout = handle_outfile(cmd);
	handle_redirections(cmd, all->env, all->exit_code);
	if (cmd->args && cmd->args[0])
	{
		if (is_builtin(cmd->args[0]))
			exec_builtin(all, saved_stdout);
		else
			exec_external(all, cmd, info, saved_stdout);
	}
	restore_stdout(saved_stdout);
	exit((0));
}
