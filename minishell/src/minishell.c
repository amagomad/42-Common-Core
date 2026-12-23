/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:05:42 by amagomad          #+#    #+#             */
/*   Updated: 2025/02/27 18:27:01 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static bool	parse(t_all *all, char *line)
{
	if (line && line[0] != '\0')
		add_history(line);
	parse_line(all, line);
	if (all->parse_error)
	{
		exit_error(all, "syntax error", NULL);
		all->parse_error = false;
		return (false);
	}
	return (true);
}

static void	handle_loop(t_all *all)
{
	char	*line;

	while (1)
	{
		line = readline("minishell > ");
		if (handle_ctrl_d(line))
		{
			free(line);
			break ;
		}
		if (!parse(all, line))
			continue ;
		free(line);
		if (!exec(all))
			all->exit_code = 127;
	}
	rl_clear_history();
}

int	main(int ac, char **av, char **env)
{
	t_all	all;

	init_data(&all, ac, av, env);
	handle_loop(&all);
	ft_free(&all);
	return (0);
}
