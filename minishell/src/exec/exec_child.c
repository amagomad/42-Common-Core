/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_child.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:02:58 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:03:00 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	handle_pipe_input(t_execinfo *info)
{
	if (info->first || !info->p_in)
		return ;
	dup2(info->p_in[0], STDIN_FILENO);
	close(info->p_in[0]);
	close(info->p_in[1]);
}

void	handle_pipe_output(t_execinfo *info)
{
	if (info->last || !info->p_out)
		return ;
	dup2(info->p_out[1], STDOUT_FILENO);
	close(info->p_out[0]);
	close(info->p_out[1]);
}

void	handle_infile(t_cmd *cmd)
{
	if (cmd->infile <= 0)
		return ;
	dup2(cmd->infile, STDIN_FILENO);
	close(cmd->infile);
}

int	handle_outfile(t_cmd *cmd)
{
	int	saved;

	saved = -1;
	if (cmd->outfile > 0)
	{
		saved = dup(STDOUT_FILENO);
		dup2(cmd->outfile, STDOUT_FILENO);
	}
	return (saved);
}

void	restore_stdout(int saved_stdout)
{
	if (saved_stdout == -1)
		return ;
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdout);
}
