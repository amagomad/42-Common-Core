/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:04:35 by amagomad          #+#    #+#             */
/*   Updated: 2025/02/27 18:22:37 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	change_old_pwd(t_env *env, char *new)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, "OLDPWD") == 0)
		{
			free(tmp->value);
			tmp->value = ft_strdup(new);
			if (!tmp->value)
				perror("Error duplicating OLD_PWD");
			return ;
		}
		tmp = tmp->next;
	}
}

void	change_pwd(t_env *env, char *new)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, "PWD") == 0)
		{
			free(tmp->value);
			tmp->value = ft_strdup(new);
			if (!tmp->value)
				perror("Error duplicating PWD");
			break ;
		}
		tmp = tmp->next;
	}
}

char	*get_home(t_env *env)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, "HOME") == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

static char	*cd_args(t_all *all, char *old_pwd)
{
	if (!getcwd(old_pwd, 4096))
	{
		free(old_pwd);
		return (NULL);
	}
	if (chdir(all->cmd->args[1]) < 0)
	{
		exit_error(all, all->cmd->args[1], "No such file or directory");
		free(old_pwd);
		return (NULL);
	}
	return (old_pwd);
}

char	*handle_function(t_all *all)
{
	char	*old_pwd;
	char	*ret;

	old_pwd = NULL;
	ret = NULL;
	old_pwd = malloc(4096);
	if (!old_pwd)
		return (NULL);
	if (!all->cmd->args[1])
		ret = cd_home(all, old_pwd);
	else
		ret = cd_args(all, old_pwd);
	return (ret);
}
