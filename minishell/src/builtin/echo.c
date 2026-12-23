/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:02:26 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:02:28 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	is_option(char *arg)
{
	int	i;

	i = 1;
	if (!arg || arg[0] != '-' || arg[1] != 'n')
		return (false);
	while (arg[i])
	{
		if (arg[i] != 'n')
			return (false);
		i++;
	}
	return (true);
}

int	ft_echo(t_all **all)
{
	int		i;
	bool	new_line;

	if (!(*all)->cmd || !(*all)->cmd->args)
		return (-1);
	i = 1;
	new_line = true;
	if ((*all)->cmd->args[i] && is_option((*all)->cmd->args[i]))
	{
		new_line = false;
		i++;
	}
	while ((*all)->cmd->args[i])
	{
		printf("%s", (*all)->cmd->args[i]);
		if ((*all)->cmd->args[i + 1])
			printf(" ");
		i++;
	}
	if (new_line)
		printf("\n");
	return (0);
}
