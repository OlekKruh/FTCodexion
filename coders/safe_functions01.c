/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_functions01.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 22:14:46 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/19 18:59:49 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	handle_cond_error(int status, t_opcode opcode)
{
	if (status == 0)
		return ;
	if (status == EINVAL && opcode == INIT)
		error_exit("The value specified by attr is invalid.");
	else if (status == EINVAL
		&& (opcode == WAIT || opcode == BROADCAST || opcode == DESTROY))
		error_exit("The value specified by cond is invalid.");
	else if (status == EBUSY && opcode == DESTROY)
		error_exit("Attempt to destroy a condition variable upon "
			"which other threads are currently blocked.");
	else if (status == EPERM && opcode == WAIT)
		error_exit("The mutex was not owned by the "
			"current thread at the time of the call.");
	else if (status == ENOMEM && opcode == INIT)
		error_exit("Insufficient memory exists to initialize "
			"the condition variable.");
}

void	safe_cond_handler(pthread_cond_t *cond, t_mtx *mutex, t_opcode opcode)
{
	if (opcode == INIT)
		handle_cond_error(pthread_cond_init(cond, NULL), opcode);
	else if (opcode == DESTROY)
		handle_cond_error(pthread_cond_destroy(cond), opcode);
	else if (opcode == WAIT)
		handle_cond_error(pthread_cond_wait(cond, mutex), opcode);
	else if (opcode == BROADCAST)
		handle_cond_error(pthread_cond_broadcast(cond), opcode);
	else
		error_exit("Wrong opcode for cond handling");
}
