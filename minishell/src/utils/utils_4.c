/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_4.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:05:02 by amagomad          #+#    #+#             */
/*   Updated: 2025/02/27 20:45:58 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	add_cmd_arg(t_cmd *current, char *str)
{
	return (add_argument_to_command(current, str));
}

bool	add_redirection_to_command(t_cmd *current, t_token *redir_token)
{
	t_token		*new_redir;
	t_token		*tmp;

	new_redir = malloc(sizeof(t_token));
	if (!new_redir)
		return (false);
	new_redir->str = ft_strdup(redir_token->str);
	new_redir->type = redir_token->type;
	new_redir->single_quote = false;
	new_redir->heredoc_delim = false;
	new_redir->quoted_delim = false;
	new_redir->next = NULL;
	if (!current->redir_tokens)
	{
		current->redir_tokens = new_redir;
		return (true);
	}
	tmp = current->redir_tokens;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new_redir;
	return (true);
}

bool	check_heredoc_next_token(t_redir_args *r)
{
	t_token	*token;

	token = *(r->tk);
	if (!token->next || token->next->type != ARG)
	{
		r->all->parse_error = true;
		exit_error(r->all, "syntax error", NULL);
		return (false);
	}
	return (true);
}

void	mark_heredoc_flags(t_token *tk)
{
	tk->heredoc_delim = true;
	if (tk->single_quote)
		tk->quoted_delim = true;
}

bool	process_heredoc_redir(t_redir_args *r)
{
	t_token	*token;

	token = *(r->tk);
	if (token->type == HEREDOC && token->next && token->next->type == ARG)
		mark_heredoc_flags(token->next);
	return (true);
}
