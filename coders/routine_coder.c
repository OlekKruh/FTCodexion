/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/19 23:22:20 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/24 22:57:59 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	coder_take_dongles(t_coder *coder)
{
	take_one_dongle(coder, coder->first_dongle);
	print_status(coder, TAKE_DONGLE);
	take_one_dongle(coder, coder->second_dongle);
	print_status(coder, TAKE_DONGLE);
}

void	coder_compile(t_coder *coder)
{
	set_long(&coder->coder_mtx, &coder->last_compile_time, get_time_ms());
	coder->compiles_counter++;
	if (coder->table->nmb_of_compiles_rqrd > 0
		&& coder->compiles_counter == coder->table->nmb_of_compiles_rqrd)
		set_bool(&coder->coder_mtx, &coder->fin_work, true);
	print_status(coder, COMPILING);
	precise_sleep_ms(coder->table->time_to_compile, coder->table);
}

void	coder_release_dongles(t_coder *coder)
{
	release_one_dongle(coder, coder->second_dongle);
	release_one_dongle(coder, coder->first_dongle);
}

void	coder_debug(t_coder *coder)
{
	print_status(coder, DEBUGGING);
	precise_sleep_ms(coder->table->time_to_debug, coder->table);
}

void	coder_refactoring(t_coder *coder)
{
	print_status(coder, REFACTORING);
	precise_sleep_ms(coder->table->time_to_refactor, coder->table);
}
