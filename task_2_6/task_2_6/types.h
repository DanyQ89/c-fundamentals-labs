#pragma once
#ifndef TYPES_H
#define TYPES_H

#include <SDL.h>
#include <stdbool.h>

typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
} App;

typedef struct {
    bool up, down, right, left, enter, reset, quit, space;
} Command_pressed;

typedef struct {
    int x;
    int y;
} Coords;

typedef struct {
    int width;
    int height;
} Size;

typedef struct {
    Coords position;
    SDL_Color color;
} Window;

typedef struct {
    Size size;
    Coords position;
    SDL_Color color;
    SDL_Color highlight_color;
    char name[256];
    char hidden_name[256];
    bool focused;
} Button;

typedef struct {
    Button buttons[32];
    int count;
} ButtonList;

typedef struct {
    Size size;
    Coords position;
    SDL_Color color;
    int health;
} Rect;

typedef struct {
    Window window;
    ButtonList buttons_list;
} Menu;


typedef struct {
    int width;
    int height;
    SDL_Surface* surface;
    SDL_Texture* texture;
    SDL_Color clear_color;
    int needs_update;
} Canvas;

typedef struct {
    int tool;           // 0=карандаш, 1=ластик, 2=линия, 3=прямоугольник, 4=окружность, 5=заливка
    int size;           // размер кисти
    int eraser_size;    // размер ластика
    SDL_Color color;    // текущий цвет
    int start_x, start_y;   // начальная точка для фигур
    int end_x, end_y;       // конечная точка для фигур
    bool is_drawing;        // рисуем ли сейчас
    bool drawing_shape;     // рисуем ли фигуру
    Canvas* temp_canvas; // для рисования фигур канвас
} Editor;

#endif