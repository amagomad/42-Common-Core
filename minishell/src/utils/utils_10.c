/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_10.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:05:24 by amagomad          #+#    #+#             */
/*   Updated: 2025/02/27 20:47:57 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	handle_arg_tokens(t_redir_args *r, t_cmd *tmp_cmd)
{
	if ((*(r->tk)) && (*(r->tk))->type == ARG)
	{
		if (!add_redirection_to_command(tmp_cmd, *(r->tk)))
			return (false);
		*(r->tk) = (*(r->tk))->next;
	}
	while ((*(r->tk)) && (*(r->tk))->type == ARG)
	{
		add_cmd_arg(tmp_cmd, (*(r->tk))->str);
		*(r->tk) = (*(r->tk))->next;
	}
	return (true);
}

void	init_parse_ctx(t_parse_ctx *ctx, char *line, bool *pe)
{
	ctx->line = line;
	ctx->pe = pe;
	ctx->head = NULL;
	ctx->tail = NULL;
	ctx->cur_str = NULL;
	ctx->redir_encountered = false;
	ctx->st.in_single_quote = false;
	ctx->st.in_double_quote = false;
	ctx->st.token_in_single_quote = false;
	ctx->st.expect_cmd = true;
	*(ctx->pe) = false;
}

bool	handle_single_quote(t_parse_ctx *ctx)
{
	char	*token_content;
	t_token	*newtoken;

	if (*(ctx->line) == '\'')
	{
		ctx->line++;
		token_content = ft_strdup("");
		if (!token_content)
			return (false);
		while (*(ctx->line) && *(ctx->line) != '\'')
		{
			token_content = append_char_local(token_content, *(ctx->line));
			ctx->line++;
		}
		if (*(ctx->line) == '\'')
			ctx->line++;
		newtoken = create_token_local(token_content, ARG);
		newtoken->single_quote = true;
		add_token_to_list(&(ctx->head), &(ctx->tail), newtoken);
		return (true);
	}
	return (false);
}

bool	handle_double_quote(t_parse_ctx *ctx)
{
	if (*(ctx->line) != '"' || ctx->st.in_single_quote)
		return (false);
	if (!ctx->st.in_double_quote)
		ctx->st.in_double_quote = true;
	else
	{
		ctx->st.in_double_quote = false;
		ctx->cur_str = append_char_local(ctx->cur_str, '\x01');
		if (!ctx->cur_str)
		{
			*(ctx->pe) = true;
			return (true);
		}
	}
	ctx->line++;
	return (true);
}

bool	handle_quotes_content(t_parse_ctx *ctx)
{
	if (!ctx->st.in_single_quote && !ctx->st.in_double_quote)
		return (false);
	ctx->cur_str = append_char_local(ctx->cur_str, *(ctx->line));
	if (!ctx->cur_str)
	{
		*(ctx->pe) = true;
		return (true);
	}
	ctx->line++;
	return (true);
}
