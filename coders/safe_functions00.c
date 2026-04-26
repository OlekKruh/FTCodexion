/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_functions.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 15:29:33 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/19 19:21:38 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// *** Safe Func ***
void	*safe_malloc(size_t size)
{
	void	*ret;

	ret = malloc(size);
	if (!ret)
		error_exit("Memory allocation failed!");
	memset(ret, 0, size);
	return (ret);
}

// *** Safe Mutex ***
static void	handle_mtx_error(int status, t_opcode opcode)
{
	if (status == 0)
		return ;
	if (status == EINVAL
		&& (opcode == LOCK || opcode == UNLOCK || opcode == DESTROY))
		error_exit("The value specified by mutex is invalid.");
	else if (status == EINVAL && opcode == INIT)
		error_exit("The value specified by attr is invalid.");
	else if (status == EDEADLK)
		error_exit("A deadlock would occur if the thread "
			"blocked waiting for mutex.");
	else if (status == EPERM)
		error_exit("The current thread does not hold a lock on mutex.");
	else if (status == ENOMEM)
		error_exit("The process cannot allocate enough memory "
			"to create another mutex.");
	else if (status == EBUSY)
		error_exit("Mutex is already locked.");
}

void	safe_mtx_handler(t_mtx *mutex, t_opcode opcode)
{
	if (opcode == LOCK)
		handle_mtx_error(pthread_mutex_lock(mutex), opcode);
	else if (opcode == UNLOCK)
		handle_mtx_error(pthread_mutex_unlock(mutex), opcode);
	else if (opcode == INIT)
		handle_mtx_error(pthread_mutex_init(mutex, NULL), opcode);
	else if (opcode == DESTROY)
		handle_mtx_error(pthread_mutex_destroy(mutex), opcode);
	else
		error_exit("Wrong opcode for mutex handling");
}

// *** Safe Threads ***
static void	handle_thread_error(int status, t_opcode opcode)
{
	if (status == 0)
		return ;
	if (status == EAGAIN)
		error_exit("System-imposed limit on the total number of threads.");
	else if (status == EPERM)
		error_exit("The caller does not have appropriate permission.");
	else if (status == EINVAL && opcode == CREATE)
		error_exit("The value specified by attr is invalid.");
	else if (status == EINVAL && (opcode == JOIN || opcode == DETACH))
		error_exit("The implementation has detected that the value "
			"specified by thread does not refer to a joinable");
	else if (status == ESRCH)
		error_exit("No thread could be found corresponding to that "
			"specified by the given thread ID, thread.");
	else if (status == EDEADLK)
		error_exit("A deadlock was detected or the value of thread "
			"specifies the calling thread.");
}

void	safe_threads_handler(pthread_t *thread, void *(*func)(void *),
							void *data, t_opcode opcode)
{
	if (opcode == CREATE)
		handle_thread_error(pthread_create(thread, NULL, func, data), opcode);
	else if (opcode == JOIN)
		handle_thread_error(pthread_join(*thread, NULL), opcode);
	else if (opcode == DETACH)
		handle_thread_error(pthread_detach(*thread), opcode);
	else
		error_exit("Wrong opcode for thread_handler:"
			" use <CREATE> <JOIN> <DETACH>");
}
