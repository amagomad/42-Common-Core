/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:04:02 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:04:03 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	input_redirection(t_cmd *cmd, bool success)
{
	int		fd;
	t_token	*tmp;

	tmp = cmd->redir_tokens;
	while (tmp)
	{
		if (tmp->type == INPUT && tmp->next && tmp->next->type == ARG)
		{
			fd = open(tmp->next->str, O_RDONLY);
			if (fd < 0)
			{
				perror(tmp->next->str);
				success = false;
			}
			else
			{
				if (cmd->infile > 0)
					close(cmd->infile);
				cmd->infile = fd;
			}
		}
		tmp = tmp->next;
	}
	return (success);
}

static bool	output_redirection(t_cmd *cmd, bool success)
{
	int		fd;
	t_token	*tmp;

	tmp = cmd->redir_tokens;
	while (tmp)
	{
		if (tmp->type == TRUNC && tmp->next && tmp->next->type == ARG)
		{
			fd = open(tmp->next->str, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (fd < 0)
			{
				perror(tmp->next->str);
				success = false;
			}
			else
			{
				if (cmd->outfile > 0)
					close(cmd->outfile);
				cmd->outfile = fd;
			}
		}
		tmp = tmp->next;
	}
	return (success);
}

static bool	append_redirection(t_cmd *cmd, bool success)
{
	int		fd;
	t_token	*tmp;

	tmp = cmd->redir_tokens;
	while (tmp)
	{
		if (tmp->type == APPEND && tmp->next && tmp->next->type == ARG)
		{
			fd = open(tmp->next->str, O_WRONLY | O_CREAT | O_APPEND, 0644);
			if (fd < 0)
			{
				perror(tmp->next->str);
				success = false;
			}
			else
			{
				if (cmd->outfile > 0)
					close(cmd->outfile);
				cmd->outfile = fd;
			}
		}
		tmp = tmp->next;
	}
	return (success);
}

static bool	heredoc_redirection(t_cmd *cmd, t_env *env, int exit_code)
{
	t_token	*tmp;
	bool	success;

	tmp = cmd->redir_tokens;
	success = true;
	while (tmp)
	{
		if (tmp->type == HEREDOC && tmp->next && tmp->next->type == ARG)
		{
			if (!do_heredoc_for_token(cmd, tmp->next, env, exit_code))
			{
				success = false;
				tmp = tmp->next;
				continue ;
			}
		}
		tmp = tmp->next;
	}
	return (success);
}

bool	handle_redirections(t_cmd *cmd, t_env *env, int exit_code)
{
	bool	success;

	success = true;
	if (!input_redirection(cmd, success))
		success = false;
	if (!output_redirection(cmd, success))
		success = false;
	if (!append_redirection(cmd, success))
		success = false;
	if (!heredoc_redirection(cmd, env, exit_code))
		success = false;
	return (success);
}
