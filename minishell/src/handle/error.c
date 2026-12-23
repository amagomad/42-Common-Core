/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:03:48 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:03:50 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	exit_error(t_all *all, char *what, char *why)
{
	if (why == NULL)
		printf("minishell: %s\n", what);
	else
		printf("minishell: %s: %s\n", what, why);
	all->exit_code = 127;
	return (-1);
}
