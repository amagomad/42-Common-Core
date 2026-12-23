/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_11.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:05:28 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:05:30 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	handle_spaces(t_parse_ctx *ctx)
{
	if (!full_is_space(*(ctx->line)) || \
			ctx->st.in_single_quote || ctx->st.in_double_quote)
		return (false);
	finalize_current_token(&(ctx->head), &(ctx->tail), \
			&(ctx->cur_str), &(ctx->st));
	ctx->line++;
	return (true);
}

bool	handle_pipe(t_parse_ctx *ctx)
{
	t_token	*pi;

	if (*(ctx->line) != '|' || ctx->st.in_single_quote \
			|| ctx->st.in_double_quote)
		return (false);
	if (ctx->tail && ctx->tail->type == PIPE)
	{
		*(ctx->pe) = true;
		return (true);
	}
	finalize_current_token(&(ctx->head), &(ctx->tail), \
			&(ctx->cur_str), &(ctx->st));
	pi = create_token_local(ft_strdup("|"), PIPE);
	if (!pi)
	{
		*(ctx->pe) = true;
		return (true);
	}
	add_token_to_list(&(ctx->head), &(ctx->tail), pi);
	ctx->line++;
	ctx->st.expect_cmd = true;
	ctx->redir_encountered = false;
	return (true);
}

bool	handle_regular_char(t_parse_ctx *ctx)
{
	if (ctx->redir_encountered)
	{
		ctx->st.expect_cmd = false;
		ctx->redir_encountered = false;
	}
	ctx->cur_str = append_char_local(ctx->cur_str, *(ctx->line));
	if (!ctx->cur_str)
	{
		*(ctx->pe) = true;
		return (false);
	}
	ctx->line++;
	return (true);
}

bool	check_unclosed_quotes(t_parse_ctx *ctx)
{
	if (ctx->st.in_single_quote || ctx->st.in_double_quote)
	{
		*(ctx->pe) = true;
		if (ctx->cur_str)
			free(ctx->cur_str);
		return (false);
	}
	return (true);
}
