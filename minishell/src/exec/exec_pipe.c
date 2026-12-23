/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:03:07 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:03:08 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	update_exit_status(t_all *all, int status)
{
	if (WIFEXITED(status))
		all->exit_code = (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		all->exit_code = (128 + WTERMSIG(status));
}

static void	handle_last_process(pid_t wpid, pid_t last_pid, \
	t_all *all, int status)
{
	if (wpid == last_pid)
		update_exit_status(all, status);
}

static void	wait_for_children(t_all *all, pid_t *pids, int count)
{
	pid_t	wpid;
	int		status;
	int		i;

	i = 0;
	while (i++ < count)
	{
		wpid = waitpid(-1, &status, 0);
		if (wpid == -1)
			continue ;
		handle_last_process(wpid, pids[count - 1], all, status);
	}
}

static void	populate_pids(t_all *all, pid_t *pids, int count)
{
	t_cmd	*cmd;
	int		i;

	cmd = all->cmd;
	i = 0;
	while (cmd && i < 256)
	{
		pids[i] = run_pipeline_cmd(all, cmd, i, count);
		cmd = cmd->next;
		i++;
	}
}

bool	exec_pipeline(t_all *all, int count)
{
	pid_t	pids[256];

	populate_pids(all, pids, count);
	wait_for_children(all, pids, count);
	signal(SIGINT, handle_sigint);
	return (true);
}
