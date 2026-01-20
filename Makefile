# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/03 13:29:51 by flaltens          #+#    #+#              #
#    Updated: 2025/12/19 14:25:44 by flaltens         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS = main.c error_handler.c file_utils.c check_map.c check_map_params.c map_utils.c check_map_solve.c map_render.c movement.c enemy_handler_bonus.c enemy_movement_bonus.c game_over_bonus.c write_score_bonus.c get_next_line.c get_next_line_utils.c

OBJS = $(SRCS:.c=.o)

LIBFTOBJS = ./libft/ft_all_is.o ./libft/ft_atoi.o ./libft/ft_calloc.o ./libft/ft_fd.o ./libft/ft_itoa.o ./libft/ft_mem.o ./libft/ft_memset_bzero.o ./libft/ft_split.o ./libft/ft_strdup.o ./libft/ft_striteri.o ./libft/ft_strjoin.o ./libft/ft_strl.o ./libft/ft_strlen.o ./libft/ft_strmapi.o ./libft/ft_strn.o ./libft/ft_str_r_chr.o ./libft/ft_strtrim.o ./libft/ft_substr.o ./libft/ft_to.o ./libft/ft_lstnew_bonus.o ./libft/ft_lstadd_back_bonus.o ./libft/ft_lstsize_bonus.o ./libft/ft_lstlast_bonus.o ./libft/ft_lstadd_front_bonus.o ./libft/ft_lstdelone_bonus.o ./libft/ft_lstclear_bonus.o ./libft/ft_lstiter_bonus.o ./libft/ft_lstmap_bonus.o ./libft/ft_printf/ft_printf.o ./libft/ft_printf/ft_print_hex.o ./libft/ft_printf/ft_print_int.o ./libft/ft_printf/ft_print_ptr.o ./libft/ft_printf/ft_print_str.o ./libft/ft_printf/ft_print_uint.o ./libft/ft_printf/ft_write_char.o

LIBFT = ./libft/libft.a

CC = cc
RM = rm -f
CFLAGS = -Wall -Werror -Wextra

NAME = so_long

all:	$(NAME)

$(NAME): $(OBJS) so_long.h get_next_line.h $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) ./libft/libft.a ./libft/ft_printf/libftprintf.a -lX11 -lXext -lmlx -gdwarf-4 -o $(NAME)

$(LIBFT): $(LIBFTOBJS)
	$(MAKE) -C libft bonus

clean:
	$(RM) $(OBJS)
	$(MAKE) -C libft clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C libft fclean_bonus

re:	fclean $(NAME)

.PHONY: all clean fclean re
