#pragma once

#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>

#define ALIVE 'O'
#define DEAD ' '

typedef struct
{
    int width;
    int height;
    int iteration;
    char **map;
} t_game;