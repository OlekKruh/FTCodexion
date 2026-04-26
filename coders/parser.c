/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 20:39:44 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/22 01:20:05 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
 * Parsing & validation
 * 1) actual numbers
 * 2) no negatives
 * 3) not greater than INT_MAX
 */
static inline bool	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

static inline bool	is_space(char c)
{
	return ((c >= 9 && c <= 13) || c == 32);
}

static const char	*valid_input(const char *str)
{
	int			len;
	const char	*fig;

	len = 0;
	while (is_space(*str))
		str++;
	if (*str == '+')
		str++;
	else if (*str == '-')
		error_exit("Invalid input. All figures must be positive!");
	if (!is_digit(*str))
		error_exit("Invalid input. Figure must consist of digits!");
	fig = str;
	while (is_digit(*str++))
		len++;
	if (len > 10)
		error_exit("Figure is to long, INT_MAX is the limit!");
	return (fig);
}

static long	ft_atol(const char *str)
{
	long	fig;

	fig = 0;
	str = valid_input(str);
	while (is_digit(*str))
		fig = (fig * 10) + (*str++ - 48);
	if (fig > INT_MAX)
		error_exit("Figure is to big. INT_MAX is the limit!");
	return (fig);
}

void	parse_data(t_table *table, char **av)
{
	table->nmb_of_coders = ft_atol(av[1]);
	table->nmr_of_dongles = table->nmb_of_coders;
	table->time_to_burnout = ft_atol(av[2]);
	table->time_to_compile = ft_atol(av[3]);
	table->time_to_debug = ft_atol(av[4]);
	table->time_to_refactor = ft_atol(av[5]);
	table->nmb_of_compiles_rqrd = ft_atol(av[6]);
	table->dongle_cooldown = ft_atol(av[7]);
	if (strcmp("fifo", av[8]) == 0 || strcmp("edf", av[8]) == 0)
		table->scheduler_type = av[8];
	else
		error_exit("Incorrect scheduler. "
			"Expected onli \"fifo\" or \"edf\"!");
}
