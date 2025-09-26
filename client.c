/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thiagouemura <thiagouemura@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 12:32:26 by thiagouemur       #+#    #+#             */
/*   Updated: 2025/09/26 16:30:21 by thiagouemur      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static volatile sig_atomic_t	g_ack = 0;

static void	on_ack(int sig)
{
	(void)sig;
	g_ack = 1;
}

static void	send_bit_sequence(int server_pid, char c)
{
	int	bit_i;
	int	bit;

	bit_i = 7;
	while (bit_i >= 0)
	{
		bit = (c >> bit_i) & 1;
		g_ack = 0;
		if (bit == 1)
			kill(server_pid, SIGUSR2);
		else
			kill(server_pid, SIGUSR1);
		while (g_ack == 0)
			pause();
		bit_i--;
	}
}

int	main(int argc, char **argv)
{
	int		server_pid;
	char	*message;

	if (argc != 3)
	{
		ft_putstr("Usage: ./client <PID> <message>\n");
		return (1);
	}
	server_pid = ft_atoi(argv[1]);
	signal(SIGUSR1, on_ack);
	ft_putstr("message send to server\n");
	message = argv[2];
	while (*message)
	{
		send_bit_sequence(server_pid, *message);
		message++;
	}
	send_bit_sequence(server_pid, '\0');
	send_bit_sequence(server_pid, '\n');
	return (0);
}
