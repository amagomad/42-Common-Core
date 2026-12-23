/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:05:38 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:05:40 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_lstadd_back(t_env **list, t_env *new)
{
	t_env	*last;

	if (*list)
	{
		last = *list;
		while (last->next)
			last = last->next;
		last->next = &*new;
	}
	else
		*list = new;
}

void	close_env_array(char **env_array)
{
	int	i;

	if (!env_array)
		return ;
	i = 0;
	while (env_array[i])
	{
		free(env_array[i]);
		i++;
	}
	free(env_array);
}

bool	is_ev_name_okay(char *str)
{
	int	i;

	i = 0;
	while (((str[i] > 64 && str[i] < 91)
			|| (str[i] > 96 && str[i] < 123))
		|| (str[i] == '_'))
		i++;
	return (str[i] == '\0');
}

void	copy_var_name(char **str_ptr, char *var_name)
{
	char	*ptr;

	ptr = var_name;
	while (**str_ptr && **str_ptr != ' ' && **str_ptr != '$')
	{
		*ptr = **str_ptr;
		ptr++;
		(*str_ptr)++;
	}
	*ptr = '\0';
}

void	init_data(t_all *all, int ac, char **av, char **env)
{
	(void) ac;
	(void) av;
	all->cmd = malloc(sizeof(t_cmd));
	all->cmd->args = NULL;
	all->cmd->next = NULL;
	all->token = malloc(sizeof(t_token));
	all->token->str = NULL;
	all->token->next = NULL;
	all->env = NULL;
	all->exit_code = 0;
	all->cmd->infile = -1;
	all->cmd->outfile = -1;
	all->pipe[0] = -1;
	all->pipe[1] = -1;
	init_env(&all->env, env);
	init_signals();
}
