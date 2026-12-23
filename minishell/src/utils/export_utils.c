/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:04:50 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:04:52 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_env	**env_to_struct_array(t_env *env, int *size)
{
	t_env	**array;
	t_env	*tmp;
	int		i;

	*size = 0;
	tmp = env;
	while (tmp)
	{
		(*size)++;
		tmp = tmp->next;
	}
	array = (t_env **)malloc(sizeof(t_env *) * (*size));
	if (!array)
		return (NULL);
	i = 0;
	tmp = env;
	while (tmp)
	{
		array[i] = tmp;
		tmp = tmp->next;
		i++;
	}
	return (array);
}

void	sort_env_array(t_env **array, int size)
{
	int		swapped;
	int		i;
	t_env	*temp;

	swapped = 1;
	while (swapped)
	{
		swapped = 0;
		i = 0;
		while (i + 1 < size)
		{
			if (ft_strcmp(array[i]->key, array[i + 1]->key) > 0)
			{
				temp = array[i];
				array[i] = array[i + 1];
				array[i + 1] = temp;
				swapped = 1;
			}
			i++;
		}
	}
}

void	print_exported(t_env **array, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		write(1, "declare -x ", 11);
		write(1, array[i]->key, ft_strlen(array[i]->key));
		if (array[i]->value)
		{
			if (array[i]->value[0] != '=')
				write(1, "=", 1);
			write(1, array[i]->value, ft_strlen(array[i]->value));
		}
		write(1, "\n", 1);
		i++;
	}
}

void	exec_noarg(t_all *all)
{
	int		size;
	t_env	**env_array;

	env_array = env_to_struct_array(all->env, &size);
	if (!env_array)
	{
		perror("Error converting env to array");
		return ;
	}
	sort_env_array(env_array, size);
	print_exported(env_array, size);
	free(env_array);
}

int	find_equal_sign(const char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == '=')
			return (i);
		i++;
	}
	return (-1);
}
