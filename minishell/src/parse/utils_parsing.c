/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_parsing.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:04:31 by amagomad          #+#    #+#             */
/*   Updated: 2025/02/27 18:34:55 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*clone_till(char *str, int j)
{
	int		i;
	char	*res;

	i = 0;
	res = malloc(sizeof(char) * (j + 1));
	while ((i < j) && str[i])
	{
		res[i] = str[i];
		i++;
	}
	res[i] = 0;
	return (res);
}

char	*ft_strjoin_custom(char *head, char *tail)
{
	int		i;
	int		j;
	char	*res;
	int		newl;

	i = 0;
	j = 0;
	if (!tail)
		return (clone_till(head, ft_strlen(head)));
	newl = ft_strlen(head) + ft_strlen(tail) + 1;
	res = malloc(sizeof(char) * (newl));
	while (head[i])
	{
		res[i] = head[i];
		i++;
	}
	while (tail[j])
	{
		res[i] = tail[j];
		i++;
		j++;
	}
	res[i] = 0;
	free(head);
	return (res);
}

char	*get_env_lst(char *key, t_env *env)
{
	while (env)
	{
		if (!ft_strcmp(key, env->key))
			return (clone_till(env->value, ft_strlen(env->value)));
		env = env->next;
	}
	return (NULL);
}

void	change_envv(char **str, t_env *env)
{
	int		i;
	bool	sq;
	bool	dq;
	int		len;

	len = ft_strlen(*str);
	if (len >= 2 && (*str)[0] == '\'' && (*str)[len - 1] == '\'')
		return ;
	i = 0;
	sq = false;
	dq = false;
	while ((*str)[i])
	{
		if ((*str)[i] == '\'' && !dq)
			sq = !sq;
		else if ((*str)[i] == '"' && !sq)
			dq = !dq;
		if (!sq && ((*str)[i] == '$' && (*str)[i + 1] && (*str)[i + 1] != 'X'))
			env_key_to_val(str, i + 1, env);
		i++;
	}
}

void	env_key_to_val(char **str, int idx, t_env *env)
{
	int		j;
	char	*value;
	char	*key;
	char	*temp;

	if ((*str)[idx] == 0)
		return ;
	j = 0;
	while ((((*str)[idx + j] >= 'A' && (*str)[idx + j] <= 'Z')
		|| ((*str)[idx + j] >= 'a' && (*str)[idx + j] <= 'z')
		|| ((*str)[idx + j] >= '0' && (*str)[idx + j] <= '9')
		|| (*str)[idx + j] == '_'))
		j++;
	key = clone_till((*str) + idx, j);
	value = get_env_lst(key, env);
	free(key);
	if (!value)
		value = "";
	temp = clone_till((*str), idx - 1);
	temp = ft_strjoin_custom(temp, value);
	temp = ft_strjoin_custom(temp, (*str) + (idx + j));
	free(*str);
	*str = clone_till(temp, ft_strlen(temp));
	free(temp);
}
