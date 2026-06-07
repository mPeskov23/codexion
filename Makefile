# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/06/06 21:05:29 by mpeskov           #+#    #+#              #
#    Updated: 2026/06/07 16:07:36 by mpeskov          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME 		=		codexion
CC	 		=		cc
CFLAGS 		=		-g -Wall -Werror -Wextra -pthread
INCLUDE		=		-I coders
SRCS_DIR	=		coders
OBJ_DIR		=		obj
CFILES		=		main.c									\
					utils/check_arguments.c					\
					utils/check_scheduler.c					\
					utils/init_struct.c						\
					utils/exit.c							\
					utils/check_time.c						\
					utils/getter.c							\
					utils/setter.c							\
					thread_management/create_thread.c		\
					thread_management/create_mutex.c		\
					thread_management/destroy.c			\
					thread_management/chained_queue.c		\
					thread_management/heap_queue.c			\
					simulation/monitoring.c					\
					simulation/coder.c						\
					simulation/logs.c						\
					simulation/scheduler_fifo.c				\
					simulation/scheduler_edf.c				\
					simulation/dongles_management.c			\

OBJS		=		$(addprefix $(OBJ_DIR)/, $(CFILES:.c=.o))

.PHONY:				all clean fclean re
.SILENT:

all:			$(NAME)

$(NAME):		$(OBJS)
					@echo "\n$(LINE) $(SUCCESS_COMPIL)$(RESET)"
					$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o:	$(SRCS_DIR)/%.c
					mkdir -p $(dir $@)
					@if [ ! -f $(OBJ_DIR)/.header_shown ]; then \
					touch $(OBJ_DIR)/.header_shown; \
					fi
					$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
					rm -rf $(OBJ_DIR)

fclean:			clean
					rm -f $(NAME)

re:				fclean all
