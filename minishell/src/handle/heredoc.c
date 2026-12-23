/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:03:57 by amagomad          #+#    #+#             */
/*   Updated: 2025/02/27 20:47:13 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	read_heredoc_lines(int write_end, t_heredoc_ctx *ctx)
{
	char	*line;
	char	*expanded;

	while (1)
	{
		line = readline("> ");
		if (!line || ft_strcmp(line, ctx->delim) == 0)
		{
			if (line)
			{
				free(line);
				line = NULL;
			}
			break ;
		}
		if (ctx->do_expand)
		{
			expanded = expand_vars_in_string(line, ctx->env, ctx->exit_code);
			free(line);
			line = expanded;
		}
		write(write_end, line, ft_strlen(line));
		write(write_end, "\n", 1);
		free(line);
	}
}

bool	do_heredoc_for_token(t_cmd *cmd, t_token *delim_token, \
	t_env *env, int exit_code)
{
	int				pipefd[2];
	t_heredoc_ctx	ctx;

	if (pipe(pipefd) < 0)
	{
		perror("pipe");
		return (false);
	}
	ctx.delim = delim_token->str;
	ctx.do_expand = !delim_token->quoted_delim;
	ctx.env = env;
	ctx.exit_code = exit_code;
	read_heredoc_lines(pipefd[1], &ctx);
	close(pipefd[1]);
	if (cmd->infile > 0)
		close(cmd->infile);
	cmd->infile = pipefd[0];
	return (true);
}
