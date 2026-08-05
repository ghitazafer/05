#include "life.h"

void print_map(t_game game)
{
    for (int x = 0; x < game.height; x++)
    {
        for (int y = 0; y < game.width; y++)
        {
            putchar(game.map[x][y]);
        }
        putchar('\n');
    }
}

void free_map(t_game *game)
{
    if (game->map)
    {
        for (int i = 0; i < game->height; ++i)
			if (game->map[i])
				free(game->map[i]);
		free(game->map);
    }
}

void fill_map(t_game *game)
{
    char buffer;
    int x = 0;
    int y = 0;
    bool draw = false;

    while(read(0, &buffer, 1) == 1)
    {
        switch(buffer)
        {
            case('w'):
                if (x > 0)
                    x--;
                break;
            case('a'):
                if (y > 0)
                    y--;
                break;
            case('s'):
                if (x < game->height)
                    x++;
                break;
            case('d'):
                if(y < game->width)
                    y++;
                break;
            case('x'):
                draw = !draw;
                break;
            default:
                continue;
        }
        if (draw && x >=0 && x < game->height && y >= 0 && y <= game->width)
            game->map[x][y] = ALIVE;
    }
}

int count(t_game game, int x, int y)
{
    int count = 0;
    for (int dx = -1; dx <= 1; dx++)
    {
        for (int dy = -1; dy <= 1; dy++)
        {
            if (dx == 0 && dy == 0)
                continue ;
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < game.height && ny >= 0 && ny < game.width && game.map[nx][ny] == ALIVE)
                count++;
        }
    }
    return count;
}

void play_game(t_game *game)
{
    char **new_map = malloc(sizeof(char *) * game->height);
    for (int x = 0; x < game->height; x++)
        new_map[x] = malloc(sizeof(char) * game->width);
    for (int x = 0; x < game->height; x++)
    {
        for (int y = 0; y < game->width; y++)
        {
            int n = count(*game, x, y);
            if (game->map[x][y] == ALIVE)
            {
                if (n == 2 || n == 3)
                    new_map[x][y] = ALIVE;
                else
                    new_map[x][y] = DEAD;
            }
            else
            {
                if (n == 3)
                    new_map[x][y] = ALIVE;
                else
                    new_map[x][y] = DEAD;
            }
        }
    }
    free_map(game);
    game->map = new_map;
}

void init_game(t_game *game, char **av)
{
    game->width = atoi(av[1]);
    game->height = atoi(av[2]);
    game->iteration = atoi(av[3]);

    game->map = malloc(sizeof(char *) * game->height);
    for (int x = 0; x < game->height; x++)
    {
        game->map[x] = malloc(sizeof(char) * game->width);
        for (int y = 0; y < game->width; y++)
            game->map[x][y] = DEAD;
    }
}

int main(int ac, char **av)
{
    if (ac != 4)
        return 1;
    t_game game;
    init_game(&game, av);
    fill_map(&game);
    for(int i = 0; i < game.iteration; i++)
        play_game(&game);
    print_map(game);
    free_map(&game);
    return 0;
}