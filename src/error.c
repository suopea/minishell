/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 11:55:01 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/12 12:00:19 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"

int	prexit(char *a, char *b, char *c, int exit)
{
	if (exit != -1)
		d()->last_exit = exit;
	ft_putstr_fd(a, STDERR);
	if (b)
	{
		ft_putstr_fd(": '", STDERR);
		ft_putstr_fd(b, STDERR);
		ft_putstr_fd("' ", STDERR);
		ft_putstr_fd(c, STDERR);
	}
	ft_putstr_fd(" :(\n", STDERR);
	d()->error = true;
	return (FAIL);
}

int	no_problem(void)
{
	return (!d()->error);
}

int	problem(void)
{
	return (d()->error);
}

