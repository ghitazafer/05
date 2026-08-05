#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
	int	x;
	int	y;
	int	size;
}	t_square;


static int	min3(int a, int b, int c)
{
	int	min = a;

	if (b < min)
		min = b;
	if (c < min)
		min = c;
	return (min);
}


static int	read_header(FILE *file, int *height,
	char *empty, char *obstacle, char *full)
{
	if (fscanf(file, "%d %c %c %c\n",
			height, empty, obstacle, full) != 4)
		return (0);

	if (*empty == *obstacle
		|| *empty == *full
		|| *obstacle == *full)
		return (0);

	return (1);
}


static char	**read_map(FILE *file, int height, int *width)
{
	char	**map;
	char	*line = NULL;
	size_t	len = 0;

	map = calloc(height, sizeof(char *));
	if (!map)
		return (NULL);

	for (int y = 0; y < height; y++)
	{
		if (getline(&line, &len, file) < 0)
			return (NULL);

		int size = strlen(line);

		if (size > 0 && line[size - 1] == '\n')
			line[size - 1] = '\0';

		if (*width == 0)
			*width = strlen(line);
		else if ((int)strlen(line) != *width)
			return (NULL);

		map[y] = line;
		line = NULL;
		len = 0;
	}

	return (map);
}


static int	**create_dp(int height, int width)
{
	int	**dp;

	dp = calloc(height + 1, sizeof(int *));
	if (!dp)
		return (NULL);

	for (int y = 0; y <= height; y++)
		dp[y] = calloc(width + 1, sizeof(int));

	return (dp);
}


static t_square	find_square(char **map, int height, int width, char empty,
	int **dp)
{
	t_square	best = {0, 0, 0};

	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			if (map[y][x] == empty)
			{
				dp[y + 1][x + 1] =
					1 + min3(
						dp[y][x + 1],
						dp[y + 1][x],
						dp[y][x]
					);

				if (dp[y + 1][x + 1] > best.size)
				{
					best.x = x;
					best.y = y;
					best.size = dp[y + 1][x + 1];
				}
			}
		}
	}

	return (best);
}


static void	fill_square(char **map, t_square square, char full)
{
	for (int y = square.y - square.size + 1;
		y <= square.y; y++)
	{
		for (int x = square.x - square.size + 1;
			x <= square.x; x++)
		{
			map[y][x] = full;
		}
	}
}


static void	print_map(char **map, int height)
{
	for (int y = 0; y < height; y++)
		printf("%s\n", map[y]);
}


static void	free_map(char **map, int height)
{
	if (!map)
		return ;

	for (int y = 0; y < height; y++)
		free(map[y]);

	free(map);
}


static void	free_dp(int **dp, int height)
{
	if (!dp)
		return ;

	for (int y = 0; y <= height; y++)
		free(dp[y]);

	free(dp);
}


int	main(int argc, char **argv)
{
	FILE		*file;
	int			height = 0;
	int			width = 0;
	char		empty;
	char		obstacle;
	char		full;
	char		**map;
	int			**dp;
	t_square	square;

	file = stdin;

	if (argc == 2)
	{
		file = fopen(argv[1], "r");
		if (!file)
			return (1);
	}

	if (!read_header(file, &height, &empty, &obstacle, &full))
		return (1);

	map = read_map(file, height, &width);
	if (!map)
		return (1);

	if (file != stdin)
		fclose(file);

	dp = create_dp(height, width);
	if (!dp)
		return (1);

	square = find_square(map, height, width, empty, dp);

	if (square.size > 0)
		fill_square(map, square, full);

	print_map(map, height);

	free_map(map, height);
	free_dp(dp, height);

	return (0);
}