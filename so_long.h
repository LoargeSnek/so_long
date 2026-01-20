/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 13:18:11 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/19 14:25:01 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <mlx.h>
# include <fcntl.h>
# include <stdio.h>

# include "./libft/libft.h"
# include "get_next_line.h"

typedef struct s_enemy_data
{
	char				orientation;
	int					y;
	int					x;
	struct s_enemy_data	*next;
}	t_enemy_data;

typedef struct s_game_data
{
	void				*game;
	void				*win;
	char				**map;
	int					moves;
	int					tc;
	int					c;
	int					px;
	int					py;
	int					ex;
	int					ey;
	struct s_enemy_data	*enemies;
}	t_game_data;

//write_score_bonus.c
void			write_score(t_game_data *game);

//game_over.c
void			game_over(t_game_data *game, char o);

//enemy_movement.c
void			do_enemy_moves(t_game_data *game);

//enemy_handler.c
void			set_up_enemies(t_game_data *game);
void			clear_enemies(t_enemy_data **lst);

//main.c
int				end_game(t_game_data *game);

//error_handler.c
void			print_exit(char *msg);
void			map_error(char **map, char *msg);

//file_utils.c
char			**read_map(char *fp);

//check_map.c
void			check_map(char **map);

//check_map_params.c
void			check_params(char **map);
int				count_c(char **map);

//check_map_solve.c
void			check_solve(char **map);

//map_utils.c
char			**map_dupe(char **map);
void			free_map(char **temp);

//map_render.c
void			set_up_map(t_game_data *game);
void			render_image(t_game_data *game, char *img_p, int y, int x);

//movement.c
int				check_key_code(int key, t_game_data *game);

#endif
