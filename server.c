/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thiagouemura <thiagouemura@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 12:32:36 by thiagouemur       #+#    #+#             */
/*   Updated: 2025/09/26 16:27:03 by thiagouemur      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static void	handler(int sig, siginfo_t *info, void *context)
{
	static t_message_data	g_data;

	(void)context;
	g_data.current_char <<= 1;
	if (sig == SIGUSR2)
		g_data.current_char |= 1;
	g_data.bit_count++;
	if (g_data.bit_count == 8)
	{
		ft_putchar(g_data.current_char);
		g_data.bit_count = 0;
		g_data.current_char = 0;
	}
	if (info && info->si_pid > 0)
		kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	sa;
	pid_t				pid;
	char				*pid_str;

	pid = getpid();
	pid_str = ft_itoa(pid);
	ft_putstr("The PID's server is: ");
	ft_putstr(pid_str);
	ft_putstr("\n");
	sa.sa_sigaction = &handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO;
	sa.sa_flags = 0;
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	if (sigaction(SIGUSR1, &sa, NULL) == -1
		|| sigaction(SIGUSR2, &sa, NULL) == -1)
		return (1);
	while (1)
		pause();
	return (0);
}
