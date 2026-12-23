/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils_2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:04:47 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:04:48 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	update_existing(t_env *env, char *k, char *v)
{
	t_env	*tmp;
	int		cmp;

	tmp = env;
	while (tmp)
	{
		cmp = ft_strcmp(tmp->key, k);
		if (cmp == 0)
		{
			free(tmp->value);
			if (v)
				tmp->value = ft_strdup(v);
			else
				tmp->value = NULL;
			return (1);
		}
		tmp = tmp->next;
	}
	return (0);
}

void	add_new_env_node(t_env **env, char *k, char *v)
{
	t_env	*new_node;
	t_env	*tmp;

	new_node = NULL;
	tmp = NULL;
	new_node = malloc(sizeof(t_env));
	if (k)
		new_node->key = ft_strdup(k);
	else
		new_node->key = NULL;
	if (v)
		new_node->value = ft_strdup(v);
	else
		new_node->value = NULL;
	new_node->next = NULL;
	tmp = *env;
	if (!tmp)
		*env = new_node;
	else
	{
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new_node;
	}
}

void	add_or_update_env(t_env **env, char *k, char *v)
{
	int	updated;

	updated = update_existing(*env, k, v);
	if (!updated)
		add_new_env_node(env, k, v);
}

char	*get_env_key(const char *str)
{
	int		eq;
	char	*key;
	int		i;

	eq = 0;
	while (str[eq] && str[eq] != '=')
		eq++;
	key = malloc(eq + 1);
	if (!key)
		return (NULL);
	i = 0;
	while (i < eq)
	{
		key[i] = str[i];
		i++;
	}
	key[i] = '\0';
	return (key);
}

char	*get_env_value2(const char *str)
{
	int		eq;
	int		len_str;
	int		i;
	char	*value;

	eq = 0;
	while (str[eq] && str[eq] != '=')
		eq++;
	if (!str[eq])
		return (NULL);
	eq++;
	len_str = ft_strlen((char *)str);
	value = malloc(len_str - eq + 1);
	if (!value)
		return (NULL);
	i = 0;
	while (str[eq])
		value[i++] = str[eq++];
	value[i] = '\0';
	return (value);
}
