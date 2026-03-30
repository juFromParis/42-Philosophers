# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jderachi <jderachi@student.42.fr>          +#+  +:+ +:+         +#+     #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/15 12:20:00 by jderachi          #+#    #+#              #
#    Updated: 2025/12/12 17:45:00 by jderachi         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Program name
NAME = philo

# Compiler and flags
CC     = cc
CFLAGS = -Wall -Wextra -Werror -g

# Colors & Blink
GREEN  = \033[32m
RED    = \033[31m
YELLOW = \033[33m
CYAN   = \033[36m
RESET  = \033[0m
BLINK = \033[5m
NOBLINK = \033[25m

RM = rm -f

# Sources
SRCS = \
	src/main.c \
	src/check.c \
	src/time.c \
	src/init.c \
	src/threads.c \
	src/status.c \
	src/actions.c \
	src/print.c \
	src/lib/ft_malloc.c \
	src/lib/ft_strlen.c \
	src/lib/ft_strdup.c \
	src/lib/ft_atoi.c \
	src/lib/ft_isdigit.c
	
# Objects
OBJS = $(SRCS:.c=.o)

# Rules
all: $(NAME)

# Compile minishell
$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(CYAN)✓ $(NAME) compiled successfully!$(RESET)"
	@echo "$(CYAN)  ____  _     _ _        "
	@echo "$(CYAN) |  _ \\| |   (_) |       "
	@echo "$(CYAN) | |_) | |__  _| | ___   "
	@echo "$(CYAN) |  __/| '_ \\| | |/ _ \\  "
	@echo "$(CYAN) | |   | | | | | | (_) | "
	@echo "$(CYAN) |_|   |_| |_|_|_|\\___/  "
	@echo "$(RESET)"

	@echo "$(RESET)"

	@echo "$(BLINK)$(GREEN)✓ $(NAME) ready to start..$(RESET)"

# Compile each .c file into a .o file
%.o: %.c
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Cleans
clean:
	@$(RM) $(OBJS)
	@echo "$(YELLOW)✓ Object files removed!$(RESET)"

fclean: clean
	@$(RM) $(NAME)
	@echo "$(YELLOW)✓ $(NAME) cleaned!$(RESET)"


re: fclean all

.PHONY: all clean fclean re