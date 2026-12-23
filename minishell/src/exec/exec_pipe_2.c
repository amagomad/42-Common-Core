/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe_2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:03:02 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:03:04 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	init_exec_info(t_execinfo *info, t_all *all, int i, int count)
{
	info->first = (i == 0);
	info->last = (i == count - 1);
	info->p_in = all->pipe;
}

static void	child_setup(t_execinfo *info, char **env, \
	char *path, int next_pipe[2])
{
	info->env_array = env;
	info->cmd_path = path;
	info->p_out = next_pipe;
	if (info->last)
		info->p_out = NULL;
	default_child_signals();
}

static void	exec_child_wrapper(t_all *all, t_cmd *cmd, t_execinfo *info)
{
	exec_child(all, cmd, (*info));
	exit(EXIT_SUCCESS);
}

static void	parent_cleanup(t_all *all, t_cmd *cmd, \
	t_execinfo info, int next_pipe[2])
{
	if (!info.first)
	{
		close(all->pipe[0]);
		close(all->pipe[1]);
	}
	if (!info.last)
	{
		all->pipe[0] = next_pipe[0];
		all->pipe[1] = next_pipe[1];
	}
	if (cmd->infile > 0)
		close(cmd->infile);
	if (cmd->outfile > 0)
		close(cmd->outfile);
}

pid_t	run_pipeline_cmd(t_all *all, t_cmd *cmd, int i, int count)
{
	char		**env_array;
	char		*cmd_path;
	int			next_pipe[2];
	pid_t		pid;
	t_execinfo	info;

	env_array = NULL;
	cmd_path = NULL;
	init_exec_info(&info, all, i, count);
	if (cmd->args && cmd->args[0])
		cmd_path = cmd_exec_prep(all, cmd, &env_array);
	if (!info.last && pipe(next_pipe) < 0)
		exit_error(all, "pipe", "error");
	handle_redirections(cmd, all->env, all->exit_code);
	pid = fork();
	signal(SIGINT, SIG_IGN);
	if (pid == 0)
	{
		child_setup(&info, env_array, cmd_path, next_pipe);
		exec_child_wrapper(all, cmd, &info);
	}
	else
		parent_cleanup(all, cmd, info, next_pipe);
	handle_tabs(env_array, cmd_path);
	return (pid);
}
