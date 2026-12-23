/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:02:34 by amagomad          #+#    #+#             */
/*   Updated: 2025/02/27 14:13:09 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	is_str_numeric(const char *s)
{
	int	i;

	i = 0;
	if (!s || !s[0])
		return (false);
	if (s[0] == '-' || s[0] == '+')
		i++;
	while (s[i])
	{
		if (!ft_isdigit(s[i]))
			return (false);
		i++;
	}
	return (true);
}

int	ft_exit(t_all *all)
{
	long	exit_val;

	printf("exit\n");
	if (!all->cmd->args[1])
		exit(all->exit_code);
	if (!is_str_numeric(all->cmd->args[1]) \
		|| (ft_strlen(all->cmd->args[1]) > 10))
	{
		printf("minishell: exit: %s: numeric argument required\n", \
		all->cmd->args[1]);
		exit(2);
	}
	if (all->cmd->args[2])
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		all->exit_code = 1;
		return (1);
	}
	exit_val = ft_atoi(all->cmd->args[1]);
	exit((unsigned char)exit_val);
	return (0);
}
