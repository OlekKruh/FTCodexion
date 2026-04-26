/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/06 21:40:01 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/22 21:12:09 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int ac, char **av)
{
	t_table	table;

	if (ac == 9)
	{
		parse_data(&table, av);
		init_data(&table);
		printf(GRN"\n=== PROJECT START ===\n\n"RST);
		run_simulation(&table);
		clean_aftermess(&table);
	}
	else
	{
		error_exit("Wrong input\n"
			BLU"Correct input sample:\n"RST
			BLU"./codexion 10 500 50 25 25 42 17 fifo"RST);
	}
	return (0);
}
