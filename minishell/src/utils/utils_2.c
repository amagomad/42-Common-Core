/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:04:54 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:04:55 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	full_is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\r'
		|| c == '\v' || c == '\f' || c == '\n');
}

t_token	*create_token_local(char *str, int type)
{
	t_token		*newt;

	newt = malloc(sizeof(t_token));
	if (!newt)
		return (NULL);
	newt->str = str;
	newt->type = type;
	newt->next = NULL;
	newt->single_quote = false;
	newt->heredoc_delim = false;
	newt->quoted_delim = false;
	return (newt);
}

void	add_token_to_list(t_token **head, t_token **tail, t_token *newt)
{
	if (!(*head))
		*head = newt;
	else
		(*tail)->next = newt;
	*tail = newt;
}

static bool	create_and_add_token(t_token **h, t_token **t, \
	char **c, t_parse_state *st)
{
	int		token_type;
	t_token	*tok;

	if (st->expect_cmd)
		token_type = CMD;
	else
		token_type = ARG;
	tok = create_token_local(*c, token_type);
	if (!tok)
	{
		free(*c);
		*c = NULL;
		return (false);
	}
	tok->single_quote = st->token_in_single_quote;
	add_token_to_list(h, t, tok);
	*c = NULL;
	st->token_in_single_quote = false;
	if (st->expect_cmd)
		st->expect_cmd = false;
	return (true);
}

void	finalize_current_token(t_token **h, t_token **t, \
	char **c, t_parse_state *st)
{
	if (*c && **c != 0)
	{
		if (!create_and_add_token(h, t, c, st))
			return ;
	}
	else if (*c)
	{
		free(*c);
		*c = NULL;
	}
}
