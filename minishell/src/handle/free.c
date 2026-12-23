/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:03:53 by amagomad          #+#    #+#             */
/*   Updated: 2025/02/27 18:24:26 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_free(t_all *all)
{
	if (!all)
		return ;
	if (all->cmd)
		handle_cmd(all->cmd);
	if (all->env)
		handle_env(all->env);
	if (all->token)
		handle_token(all->token);
}

void	handle_cmd(t_cmd *cmd)
{
	t_cmd	*tmp;
	int		i;

	while (cmd)
	{
		tmp = cmd->next;
		if (cmd->args)
		{
			i = 0;
			while (cmd->args[i])
				free(cmd->args[i++]);
			free(cmd->args);
		}
		free(cmd);
		cmd = tmp;
	}
}

void	handle_env(t_env *env)
{
	t_env	*tmp;

	while (env)
	{
		tmp = env->next;
		free(env->key);
		free(env->value);
		free(env);
		env = tmp;
	}
}

void	handle_token(t_token *token)
{
	t_token	*tmp;

	while (token)
	{
		tmp = token->next;
		if (token->str)
			free(token->str);
		free(token);
		token = tmp;
	}
}

bool	handle_tabs(char **env_array, char *cmd_path)
{
	int		i;

	i = 0;
	if (env_array)
	{
		while (env_array[i])
			free(env_array[i++]);
		free(env_array);
	}
	if (cmd_path)
		free(cmd_path);
	return (false);
}
