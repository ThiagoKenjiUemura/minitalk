/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thiagouemura <thiagouemura@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 12:32:33 by thiagouemur       #+#    #+#             */
/*   Updated: 2025/09/26 16:19:48 by thiagouemur      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include <unistd.h>
# include <signal.h>
# include <stdlib.h>

typedef struct s_message_data
{
	char	current_char;
	int		bit_count;

}			t_message_data;

void	ft_putchar(char c);
void	ft_putstr(char *str);
char	*ft_itoa(int n);
int		ft_atoi(const char *nptr);

#endif