/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:04:43 by amagomad          #+#    #+#             */
/*   Updated: 2025/02/27 16:51:21 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	malloc_env(t_env **envp, char *line)
{
	int		i;
	int		index;

	i = 0;
	(*envp) = (t_env *)malloc(sizeof(t_env));
	while (line[i + 1] != '=' && line[i + 1] != '\0')
		i++;
	(*envp)->key = (char *)malloc(sizeof(char) * (i + 2));
	(*envp)->key[i + 1] = '\0';
	if (line[i + 1] == '\0')
	{
		(*envp)->value = (char *)malloc(sizeof(char));
		(*envp)->value[0] = '\0';
	}
	else
	{
		i += 1;
		index = i;
		while (line[i])
			i++;
		(*envp)->value = (char *)malloc(sizeof(char) * (i - index + 2));
		(*envp)->value[i - index + 1] = '\0';
	}
}

char	*get_env_value(char *key, char **env)
{
	int		i;
	size_t	key_len;

	i = 0;
	key_len = ft_strlen(key);
	while (env[i])
	{
		if (strncmp(env[i], key, key_len) == 0 && env[i][key_len] == '=')
			return (env[i] + key_len + 1);
		i++;
	}
	return (NULL);
}

char	*replace_env_vars(char *str, char **env)
{
	char	*result;
	char	*res_ptr;
	char	*str_ptr;
	char	*value;
	char	var_name[256];

	str_ptr = str;
	result = malloc(strlen(str) + 1);
	res_ptr = malloc(strlen(str) + 1);
	while (*str_ptr)
	{
		if (*str_ptr == '$')
		{
			str_ptr++;
			copy_var_name(&str_ptr, var_name);
			value = get_env_value(var_name, env);
			if (value)
				while (*value)
					*res_ptr++ = *value++;
		}
		else
			*res_ptr++ = *str_ptr++;
	}
	*res_ptr = '\0';
	return (result);
}

void	init_node(t_env **new_node, char *env_str)
{
	malloc_env(new_node, env_str);
	(*new_node)->equal = false;
	(*new_node)->key[0] = '\0';
	(*new_node)->value[0] = '\0';
	(*new_node)->next = NULL;
}

void	extract_key_value(t_env *node, char *env_str)
{
	int	i;
	int	k;

	i = 0;
	k = 0;
	while (env_str[i] && env_str[i] != '=')
	{
		node->key[i] = env_str[i];
		i++;
	}
	node->key[i] = '\0';
	if (env_str[i] == '=')
	{
		node->equal = true;
		i++;
	}
	while (env_str[i])
	{
		node->value[k] = env_str[i];
		i++;
		k++;
	}
	node->value[k] = '\0';
}
