/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_6.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:05:09 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:05:11 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	handle_pipe_token(t_cmd **current, t_all *all, t_token *tk)
{
	if (is_syntax_error_pipe(all, tk))
		return (false);
	*current = NULL;
	return (true);
}

bool	handle_cmd_token(t_cmd **current, t_cmd **head_cmd, \
	t_cmd **prev, t_token *tk)
{
	if (!(*current))
	{
		*current = create_new_command();
		if (!(*head_cmd))
			*head_cmd = *current;
		if (*prev)
			(*prev)->next = *current;
		*prev = *current;
	}
	if (!add_cmd_arg(*current, tk->str))
		return (false);
	return (true);
}

bool	handle_arg_token(t_cmd *current, t_token *tk)
{
	if (current)
		if (!add_cmd_arg(current, tk->str))
			return (false);
	return (true);
}

bool	process_token(t_proc_args *p)
{
	t_redir_args	r;

	set_redir_args(&r, p);
	if ((*(p->tk))->type == PIPE)
		return (process_pipe(p));
	if ((*(p->tk))->type == CMD)
		return (process_cmd(p));
	if ((*(p->tk))->type == ARG)
		return (process_arg(p));
	if ((*(p->tk))->type == INPUT || (*(p->tk))->type == TRUNC
		|| (*(p->tk))->type == APPEND || (*(p->tk))->type == HEREDOC)
		return (process_redir(&r));
	return (true);
}
