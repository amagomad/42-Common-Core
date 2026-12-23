/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:02:15 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:02:18 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	save_fds(int *stdin_copy, int *stdout_copy)
{
	*stdin_copy = dup(STDIN_FILENO);
	*stdout_copy = dup(STDOUT_FILENO);
}

static void	restore_fds(int stdin_copy, int stdout_copy)
{
	dup2(stdin_copy, STDIN_FILENO);
	dup2(stdout_copy, STDOUT_FILENO);
	close(stdin_copy);
	close(stdout_copy);
}

static void	apply_input_redirection(t_cmd *cmd)
{
	if (cmd->infile <= 0)
		return ;
	dup2(cmd->infile, STDIN_FILENO);
	close(cmd->infile);
	cmd->infile = -1;
}

static void	apply_output_redirection(t_cmd *cmd)
{
	if (cmd->outfile <= 0)
		return ;
	dup2(cmd->outfile, STDOUT_FILENO);
	close(cmd->outfile);
	cmd->outfile = -1;
}

bool	handle_builtin(t_all *all)
{
	int	saved_stdin;
	int	saved_stdout;

	save_fds(&saved_stdin, &saved_stdout);
	if (!handle_redirections(all->cmd, all->env, all->exit_code))
	{
		restore_fds(saved_stdin, saved_stdout);
		return (false);
	}
	apply_input_redirection(all->cmd);
	apply_output_redirection(all->cmd);
	builtin_exec(all);
	restore_fds(saved_stdin, saved_stdout);
	return (true);
}
