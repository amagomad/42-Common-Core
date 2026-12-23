/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_7.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:05:13 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:05:15 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	handle_exit_code(t_expand *ex)
{
	ex->ns = g_expand_exitcode(ex->ns, &ex->i, ex->exit_code);
	ex->i++;
}

static void	handle_variable(t_expand *ex)
{
	int		start;
	char	*var_name;
	char	*env_val;

	start = ex->i + 1;
	ex->i++;
	while (ex->str[ex->i] && (ft_isalnum(ex->str[ex->i]) \
		|| ex->str[ex->i] == '_'))
		ex->i++;
	var_name = ft_substr(ex->str, start, ex->i - start);
	env_val = get_env2(ex->env, var_name);
	free(var_name);
	if (!env_val)
		env_val = "";
	ex->ns = ft_strjoin_free(ex->ns, env_val, true, false);
}

static void	handle_regular_char1(t_expand *ex)
{
	ex->ns = append_char_local(ex->ns, ex->str[ex->i]);
	ex->i++;
}

static void	handle_dollar(t_expand *ex)
{
	if (ex->str[ex->i + 1] == '?')
		handle_exit_code(ex);
	else
		handle_variable(ex);
}

char	*expand_vars_in_string(const char *str, t_env *env, int exit_code)
{
	t_expand	ex;

	ex.ns = NULL;
	ex.i = 0;
	ex.str = str;
	ex.env = env;
	ex.exit_code = exit_code;
	while (ex.str[ex.i])
	{
		if (ex.str[ex.i] == '$')
			handle_dollar(&ex);
		else
			handle_regular_char1(&ex);
	}
	ex.ns = remove_sentinels(ex.ns);
	return (ex.ns);
}
