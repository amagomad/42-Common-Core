/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils_2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:04:39 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:04:40 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	count_env_vars(t_env *env)
{
	int		count;
	t_env	*current;

	count = 0;
	current = env;
	while (current)
	{
		count++;
		current = current->next;
	}
	return (count);
}

char	*build_env_entry(t_env *env_entry)
{
	char	*entry;
	size_t	key_len;
	size_t	val_len;

	key_len = ft_strlen(env_entry->key);
	val_len = 0;
	if (env_entry->value)
		val_len = ft_strlen(env_entry->value);
	entry = malloc(key_len + val_len + 2);
	if (entry == NULL)
		return (NULL);
	ft_strlcpy(entry, env_entry->key, key_len + 1);
	ft_strlcat(entry, "=", key_len + 2);
	if (env_entry->value)
		ft_strlcat(entry, env_entry->value, key_len + val_len + 2);
	return (entry);
}

void	free_env_array(char **env_array, int count)
{
	int		i;

	i = 0;
	while (i < count)
	{
		free(env_array[i]);
		i++;
	}
	free(env_array);
}

char	**env_to_array(t_all *all)
{
	char	**env_array;
	t_env	*current;
	int		count;
	int		i;

	count = count_env_vars(all->env);
	env_array = malloc(sizeof(char *) * (count + 1));
	if (env_array == NULL)
		return (NULL);
	current = all->env;
	i = 0;
	while (current)
	{
		env_array[i] = build_env_entry(current);
		if (env_array[i] == NULL)
		{
			free_env_array(env_array, i);
			return (NULL);
		}
		i++;
		current = current->next;
	}
	env_array[i] = NULL;
	return (env_array);
}

void	init_env(t_env **list, char **env)
{
	t_env	*new_node;
	int		j;

	j = 0;
	while (env[j])
	{
		new_node = NULL;
		init_node(&new_node, env[j]);
		extract_key_value(new_node, env[j]);
		ft_lstadd_back(list, new_node);
		j++;
	}
}
