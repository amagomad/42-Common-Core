/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_quotes.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:04:20 by amagomad          #+#    #+#             */
/*   Updated: 2025/02/27 18:48:49 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_token	*finish_tokenization(t_token **h, t_token **t, \
	char **c, t_parse_state *st)
{
	finalize_current_token(h, t, c, st);
	return (*h);
}

t_token	*read_line_loop(char *line, bool *pe)
{
	t_parse_ctx	ctx;

	init_parse_ctx(&ctx, line, pe);
	while (*(ctx.line))
	{
		if (handle_single_quote(&ctx))
			continue ;
		if (handle_double_quote(&ctx))
			continue ;
		if (handle_quotes_content(&ctx))
			continue ;
		if (handle_spaces(&ctx))
			continue ;
		if (handle_pipe(&ctx))
			continue ;
		if (handle_redirection(&ctx))
			continue ;
		if (!handle_regular_char(&ctx))
			return (ctx.head);
	}
	if (!check_unclosed_quotes(&ctx))
		return (ctx.head);
	return (finish_tokenization(&(ctx.head),
			&(ctx.tail), &(ctx.cur_str), &(ctx.st)));
}

t_token	*tokenize_with_quotes(char *line, bool *parse_error, \
	t_env *env, int exit_code)
{
	t_token	*head;

	head = read_line_loop(line, parse_error);
	if (!(*parse_error) && head)
		replace_env_variables(env, head, exit_code);
	return (head);
}
