/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_12.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:05:33 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:05:34 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	get_redir_type(const char *line)
{
	if (*line == '>' && *(line + 1) == '>')
		return (APPEND);
	if (*line == '>')
		return (TRUNC);
	if (*line == '<' && *(line + 1) == '<')
		return (HEREDOC);
	return (INPUT);
}

static char	*get_redir_string(int rt)
{
	char	*rs;

	rs = NULL;
	if (rt == APPEND)
		rs = ft_strdup(">>");
	else if (rt == HEREDOC)
		rs = ft_strdup("<<");
	else if (rt == TRUNC)
		rs = ft_strdup(">");
	else
		rs = ft_strdup("<");
	return (rs);
}

bool	handle_redirection(t_parse_ctx *ctx)
{
	t_token	*rd;
	char	*rs;
	int		rt;

	if ((*(ctx->line) != '>' && *(ctx->line) != '<')
		|| ctx->st.in_single_quote || ctx->st.in_double_quote)
		return (false);
	finalize_current_token(&(ctx->head), &(ctx->tail), \
			&(ctx->cur_str), &(ctx->st));
	rt = get_redir_type(ctx->line);
	rs = get_redir_string(rt);
	rd = create_token_local(rs, rt);
	if (!rd)
	{
		*(ctx->pe) = true;
		return (true);
	}
	add_token_to_list(&(ctx->head), &(ctx->tail), rd);
	ctx->redir_encountered = true;
	if (rt == APPEND || rt == HEREDOC)
		ctx->line += 2;
	else
		ctx->line++;
	return (true);
}
