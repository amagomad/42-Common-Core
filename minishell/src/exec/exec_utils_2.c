/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:03:22 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:03:23 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*check_absolute_relative(char *cmd)
{
	if (!cmd)
		return (NULL);
	if ((cmd[0] == '/' || cmd[0] == '.') && access(cmd, F_OK) == 0)
		return (ft_strdup(cmd));
	return (NULL);
}

static char	*build_full_path(char *dir, char *cmd)
{
	char	*full;
	int		len_dir;
	int		len_cmd;

	len_dir = ft_strlen(dir);
	len_cmd = ft_strlen(cmd);
	full = malloc(len_dir + len_cmd + 2);
	if (!full)
		return (NULL);
	ft_strlcpy(full, dir, len_dir + 1);
	ft_strlcat(full, "/", len_dir + 2);
	ft_strlcat(full, cmd, len_dir + len_cmd + 2);
	return (full);
}

static char	*try_path_dirs(char *cmd, char *path_env)
{
	int		i;
	int		j;
	char	dir[4096];
	char	*full;

	i = 0;
	while (path_env && path_env[i])
	{
		j = 0;
		while (path_env[i] && path_env[i] != ':' && j < 4095)
			dir[j++] = path_env[i++];
		dir[j] = 0;
		if (dir[0])
		{
			full = build_full_path(dir, cmd);
			if (full && access(full, F_OK) == 0)
				return (full);
			if (full)
				free(full);
		}
		if (path_env[i] == ':')
			i++;
	}
	return (NULL);
}

char	*find_command_path(char *cmd, t_env *env)
{
	char	*path_env;
	char	*abs_rel;
	char	*res;

	abs_rel = check_absolute_relative(cmd);
	if (abs_rel)
		return (abs_rel);
	path_env = NULL;
	while (env)
	{
		if (ft_strcmp(env->key, "PATH") == 0)
		{
			path_env = env->value;
			break ;
		}
		env = env->next;
	}
	res = try_path_dirs(cmd, path_env);
	return (res);
}
