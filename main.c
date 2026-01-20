/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 13:18:45 by flaltens          #+#    #+#             */
/*   Updated: 2025/12/19 14:27:35 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*typedef struct	s_data
{
	void	*img;
	char	*add;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}	t_data;

static void	my_mlx_pixel_put(t_data *data, int x, int y, int color)
{
	char *dst;

	dst = data->add + (y * data->line_length + x * (data->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}*/

/*static int	print_key_code(int key, void *p)
{
	if (p != 0)
		return (1);
	ft_printf("%d\n", key);
	return (0);
}*/

int	end_game(t_game_data *game)
{
	int	i;

	i = 0;
	while (game->map[i] != NULL)
	{
		free(game->map[i]);
		i++;
	}
	free(game->map);
	mlx_destroy_window(game->game, game->win);
	mlx_destroy_display(game->game);
	free(game->game);
	clear_enemies(&(game->enemies));
	exit (0);
	return (0);
}

/*static void	print_map(char **map)
{
	int	y;

	y = 0;
	while (map[y] != NULL)
	{
		printf("%s\n", map[y]);
		y++;
	}
}*/

static void	find_exit_coords(t_game_data *game)
{
	int	y;
	int	x;

	y = 0;
	while (game->map[y] != NULL)
	{
		x = 0;
		while (game->map[y][x] != '\0')
		{
			if (game->map[y][x] == 'E')
				break ;
			x++;
		}
		if (game->map[y][x] == 'E')
			break ;
		y++;
	}
	game->ey = y;
	game->ex = x;
}

static void	set_up_game(t_game_data *game)
{
	int	x;
	int	y;

	game->tc = count_c(game->map);
	game->c = 0;
	y = 0;
	while (game->map[y] != NULL)
	{
		x = 0;
		while (game->map[y][x] != '\0')
		{
			if (game->map[y][x] == 'P')
				break ;
			x++;
		}
		if (game->map[y][x] == 'P')
			break ;
		y++;
	}
	game->px = x;
	game->py = y;
	game->moves = 0;
	find_exit_coords(game);
	game->game = mlx_init();
	set_up_map(game);
}

static void	check_file_name(char *name)
{
	while (*name != '\0')
	{
		if (*name == '.')
			if (ft_strnstr(name, ".ber", 4) != NULL && name[4] == '\0')
				return ;
		name++;
	}
	print_exit("Name Format is incorrect (expected: *.ber)!\n");
}

int	main(int argc, char **argv)
{
	t_game_data		game;

	if (argc != 2)
		print_exit("Wrong Amount of Parameters (expected: 2)!\n");
	check_file_name(argv[1]);
	game.map = read_map(argv[1]);
	check_map(game.map);
	set_up_enemies(&game);
	set_up_game(&game);
	mlx_string_put(game.game, game.win, 20, 15, 0xffffff, "Score: ");
	mlx_key_hook(game.win, check_key_code, &game);
	mlx_hook(game.win, 17, 0L, end_game, &game);
	mlx_loop(game.game);
}
