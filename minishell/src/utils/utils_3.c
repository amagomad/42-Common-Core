/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:04:58 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:04:59 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_cmd	*create_new_command(void)
{
	t_cmd	*new_cmd;

	new_cmd = malloc(sizeof(t_cmd));
	if (!new_cmd)
		return (NULL);
	new_cmd->skip_cmd = false;
	new_cmd->infile = -1;
	new_cmd->outfile = -1;
	new_cmd->args = NULL;
	new_cmd->redir_tokens = NULL;
	new_cmd->next = NULL;
	return (new_cmd);
}

int	count_args(char **args)
{
	int	count;

	count = 0;
	while (args && args[count])
		count++;
	return (count);
}

bool	copy_old_args(char **dest, char **src, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		dest[i] = src[i];
		i++;
	}
	return (true);
}

bool	duplicate_new_arg(char **dest, const char *arg, int index)
{
	dest[index] = ft_strdup(arg);
	if (!dest[index])
		return (false);
	dest[index + 1] = NULL;
	return (true);
}

bool	add_argument_to_command(t_cmd *current, const char *arg)
{
	int		count;
	char	**newargs;
	bool	status;

	count = count_args(current->args);
	newargs = malloc(sizeof(char *) * (count + 2));
	if (!newargs)
		return (false);
	status = copy_old_args(newargs, current->args, count);
	if (!status)
	{
		free(newargs);
		return (false);
	}
	status = duplicate_new_arg(newargs, arg, count);
	if (!status)
	{
		free(newargs);
		return (false);
	}
	if (current->args)
		free(current->args);
	current->args = newargs;
	return (true);
}
