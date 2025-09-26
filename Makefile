# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: thiagouemura <thiagouemura@student.42.f    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/24 12:32:31 by thiagouemur       #+#    #+#              #
#    Updated: 2025/09/26 14:49:34 by thiagouemur      ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CLIENT = client
SERVER = server

CLIENT_SRC = client.c
SERVER_SRC = server.c
UTILS_SRC = utils.c

SERVER_FILES = $(SERVER_SRC) $(UTILS_SRC)
CLIENT_FILES = $(CLIENT_SRC) $(UTILS_SRC)

CLIENT_OBJS = $(CLIENT_FILES:.c=.o)
SERVER_OBJS = $(SERVER_FILES:.c=.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror

all: $(CLIENT_OBJS) $(SERVER_OBJS) $(CLIENT) $(SERVER)

$(SERVER): $(SERVER_OBJS)
	$(CC) $(CFLAGS) $(SERVER_OBJS) -o $(SERVER)

$(CLIENT): $(CLIENT_OBJS)
	$(CC) $(CFLAGS) $(CLIENT_OBJS) -o $(CLIENT)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(CLIENT_OBJS) $(SERVER_OBJS)

fclean: clean
	rm -f $(CLIENT) $(SERVER)

re: fclean all

.PHONY: all clean fclean re