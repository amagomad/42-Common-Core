/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_9.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:05:21 by amagomad          #+#    #+#             */
/*   Updated: 2025/02/27 20:37:34 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	add_chars_no_sentinel(const char *str, char **res)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if ((unsigned char)str[i] != '\x01')
		{
			*res = append_char_local(*res, str[i]);
			if (!(*res))
				return (false);
		}
		i++;
	}
	return (true);
}

char	*remove_sentinels(char *str)
{
	char	*res;

	if (!str)
		return (NULL);
	res = ft_strdup("");
	if (!res)
	{
		free(str);
		return (NULL);
	}
	if (!add_chars_no_sentinel(str, &res))
	{
		free(str);
		return (NULL);
	}
	free(str);
	return (res);
}

char	*get_env2(t_env *env, const char *name)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, name) == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

char	*g_expand_exitcode(char *ns, int *i, int exit_code)
{
	char	*ecs;
	char	*joined;

	ecs = ft_itoa(exit_code);
	joined = ft_strjoin_free(ns, ecs, true, true);
	(*i)++;
	return (joined);
}

void	replace_env_variables(t_env *env, t_token *head, int exit_code)
{
	t_token		*current;
	t_token		*previous;
	char		*expanded;

	current = head;
	previous = NULL;
	while (current)
	{
		if (current->single_quote)
		{
			previous = current;
			current = current->next;
			continue ;
		}
		if (!current->heredoc_delim
			&& !(previous && previous->type \
				== HEREDOC && current->str[0] == '$'))
		{
			expanded = expand_vars_in_string(current->str, env, exit_code);
			free(current->str);
			current->str = expanded;
		}
		previous = current;
		current = current->next;
	}
}
