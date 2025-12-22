# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: acaldeir <acaldeir@student.42lisboa.com>   +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/11 14:32:27 by acaldeir          #+#    #+#              #
#    Updated: 2025/12/22 11:17:25 by acaldeir         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap
BONUS = checker

SRC = push_swap.c parse.c parse_utils.c parse_split.c build_stack.c \
		stack_utils.c push_swap_utils.c base_moves.c rotate_moves.c turk_sort.c \
		turk_sort_calcs.c turk_sort_do.c

SRC_BONUS = Checker/checker.c Checker/checker_helpers.c \
			Checker/get_next_line.c Checker/get_next_line_utils.c \
			parse.c parse_utils.c parse_split.c build_stack.c stack_utils.c \
			push_swap_utils.c base_moves.c rotate_moves.c

OBJS = ${SRC:.c=.o}
OBJS_BONUS = ${SRC_BONUS:.c=.o}

CC = cc
RM = rm -f
CFLAGS = -Wall -Wextra -Werror -g
LDFLAGS = -no-pie

.c.o:
		${CC} ${CFLAGS} -c $< -o ${<:.c=.o}

$(NAME): ${OBJS}
		${CC} ${CFLAGS} ${LDFLAGS} ${OBJS} -o ${NAME}

$(BONUS): ${OBJS_BONUS}
		${CC} ${CFLAGS} ${LDFLAGS} ${OBJS_BONUS} -o ${BONUS}

all:	${NAME}

bonus: ${BONUS}

clean:
		${RM} ${OBJS} ${OBJS_BONUS}

fclean: clean
		${RM} ${NAME} ${BONUS}

re: fclean all

rebonus: fclean bonus

.PHONY: all bonus clean fclean re rebonus