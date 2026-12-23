/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:02:22 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:02:24 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*cd_home(t_all *all, char *old_pwd)
{
	char	*home;

	home = get_home(all->env);
	if (!home)
	{
		free(old_pwd);
		return (NULL);
	}
	if (!getcwd(old_pwd, 4096))
	{
		free(old_pwd);
		return (NULL);
	}
	if (chdir(home) < 0)
	{
		free(old_pwd);
		return (NULL);
	}
	return (old_pwd);
}

int	ft_cd(t_all *all)
{
	char	buffer[4096];
	char	*old_pwd;

	old_pwd = handle_function(all);
	if (!old_pwd)
		return (-1);
	if (!getcwd(buffer, sizeof(buffer)))
	{
		free(old_pwd);
		return (-1);
	}
	change_old_pwd(all->env, old_pwd);
	change_pwd(all->env, buffer);
	free(old_pwd);
	return (0);
}
