/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_5.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:05:06 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:05:07 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	set_redir_args(t_redir_args *r, t_proc_args *p)
{
	r->curr = p->current;
	r->head_cmd = p->head_cmd;
	r->prev = p->prev;
	r->tk = p->tk;
	r->all = p->all;
}

bool	process_pipe(t_proc_args *p)
{
	if (!handle_pipe_token(p->current, p->all, *(p->tk)))
		return (false);
	*(p->tk) = (*(p->tk))->next;
	return (true);
}

bool	process_cmd(t_proc_args *p)
{
	if (!handle_cmd_token(p->current, p->head_cmd, p->prev, *(p->tk)))
		return (false);
	*(p->tk) = (*(p->tk))->next;
	return (true);
}

bool	process_arg(t_proc_args *p)
{
	if (!handle_arg_token(*(p->current), *(p->tk)))
		return (false);
	*(p->tk) = (*(p->tk))->next;
	return (true);
}

bool	process_redir(t_redir_args *r)
{
	if (!add_cmd_redir(r))
		return (false);
	return (true);
}
