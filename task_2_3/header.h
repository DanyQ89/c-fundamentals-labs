#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <stdbool.h>
#include <SDL.h>


typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
} App;

typedef struct {
    bool up, down, right, left, enter, reset, quit;
} Command_pressed;

typedef struct {
    int x;
    int y;
} Coords;


typedef struct {
    Coords position;
    SDL_Color color;
} Window;

typedef struct {
    Coords position;
    SDL_Color color;
    SDL_Color highlight_color;
    char name[256];
} Button;


typedef struct {
    Button buttons[16];
    int count;
} ButtonsList;

typedef struct {
    Window window;
    ButtonsList buttons_list;
} Menu;

enum {
    LEFT = SDL_SCANCODE_LEFT,
    RIGHT = SDL_SCANCODE_RIGHT,
    UP = SDL_SCANCODE_UP,
    DOWN = SDL_SCANCODE_DOWN,
    ENTER = SDL_SCANCODE_RETURN,
    RESET = SDL_SCANCODE_R,
    QUIT = SDL_SCANCODE_ESCAPE
};




#endif