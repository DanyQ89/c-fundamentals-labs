#pragma once
#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <stdbool.h>
#include <SDL.h>
#include <SDL_ttf.h>

#define WINDOW_WIDTH 1000
#define WINDOW_HEIGHT 1000
#define CANVAS_HEIGHT 600
#define CANVAS_WIDTH 900
#define CANVAS_X 50
#define CANVAS_Y 300

enum {
    LEFT = SDL_SCANCODE_LEFT,
    RIGHT = SDL_SCANCODE_RIGHT,
    UP = SDL_SCANCODE_UP,
    DOWN = SDL_SCANCODE_DOWN,
    ENTER = SDL_SCANCODE_RETURN,
    RESET = SDL_SCANCODE_R,
    QUIT = SDL_SCANCODE_ESCAPE,
    SPACE = SDL_SCANCODE_SPACE
};

#endif
