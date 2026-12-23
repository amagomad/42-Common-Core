/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:04:25 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:04:27 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	alloc_new_cmd_if_needed(t_redir_args *r)
{
	t_cmd	*tmp_cmd;

	tmp_cmd = *(r->curr);
	if (!tmp_cmd)
	{
		tmp_cmd = create_new_command();
		if (!(r->head_cmd && *(r->head_cmd)))
			*(r->head_cmd) = tmp_cmd;
		if (r->prev && *(r->prev))
			(*(r->prev))->next = tmp_cmd;
		*(r->curr) = tmp_cmd;
	}
	return (true);
}

bool	add_cmd_redir(t_redir_args *r)
{
	t_cmd	*tmp_cmd;
	bool	ok;

	ok = alloc_new_cmd_if_needed(r);
	if (!ok)
		return (false);
	tmp_cmd = *(r->curr);
	if ((*(r->tk))->type != HEREDOC)
		if (!check_heredoc_next_token(r))
			return (false);
	if (!add_redirection_to_command(tmp_cmd, *(r->tk)))
		return (false);
	process_heredoc_redir(r);
	*(r->tk) = (*(r->tk))->next;
	if (!handle_arg_tokens(r, tmp_cmd))
		return (false);
	while ((*(r->tk)) && ((*(r->tk))->type == TRUNC
			|| (*(r->tk))->type == APPEND
			|| (*(r->tk))->type == INPUT
			|| (*(r->tk))->type == HEREDOC))
		if (!add_cmd_redir(r))
			return (false);
	return (true);
}

bool	is_syntax_error_pipe(t_all *all, t_token *tk)
{
	if (!tk->next || tk->next->type == PIPE || tk->next->type == INPUT
		|| tk->next->type == TRUNC || tk->next->type == APPEND
		|| tk->next->type == HEREDOC)
	{
		all->parse_error = true;
		exit_error(all, "syntax error", NULL);
		return (true);
	}
	return (false);
}

t_cmd	*build_cmds(t_token *tokens, t_all *all)
{
	t_cmd		*head_cmd;
	t_cmd		*current;
	t_cmd		*prev;
	t_token		*tk;
	t_proc_args	p;

	head_cmd = NULL;
	current = NULL;
	prev = NULL;
	tk = tokens;
	while (tk)
	{
		p.tk = &tk;
		p.current = &current;
		p.head_cmd = &head_cmd;
		p.prev = &prev;
		p.all = all;
		if (!process_token(&p))
		{
			handle_cmd(head_cmd);
			return (NULL);
		}
	}
	return (head_cmd);
}

void	parse_line(t_all *all, char *line)
{
	bool	local_parse_error;

	local_parse_error = false;
	handle_token(all->token);
	handle_cmd(all->cmd);
	all->token = tokenize_with_quotes(line, &local_parse_error, \
		all->env, all->exit_code);
	if (local_parse_error)
	{
		all->parse_error = true;
		handle_token(all->token);
		all->token = NULL;
		all->cmd = NULL;
		return ;
	}
	all->cmd = build_cmds(all->token, all);
	all->parse_error = false;
}
