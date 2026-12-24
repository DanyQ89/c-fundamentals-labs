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
    int tool;           // 0=РєР°СЂР°РЅРґР°С€, 1=Р»Р°СЃС‚РёРє, 2=Р»РёРЅРёСЏ, 3=РїСЂСЏРјРѕСѓРіРѕР»СЊРЅРёРє, 4=РѕРєСЂСѓР¶РЅРѕСЃС‚СЊ, 5=Р·Р°Р»РёРІРєР°
    int size;           // СЂР°Р·РјРµСЂ РєРёСЃС‚Рё
    int eraser_size;    // СЂР°Р·РјРµСЂ Р»Р°СЃС‚РёРєР°
    SDL_Color color;    // С‚РµРєСѓС‰РёР№ С†РІРµС‚
    int start_x, start_y;   // РЅР°С‡Р°Р»СЊРЅР°СЏ С‚РѕС‡РєР° РґР»СЏ С„РёРіСѓСЂ
    int end_x, end_y;       // РєРѕРЅРµС‡РЅР°СЏ С‚РѕС‡РєР° РґР»СЏ С„РёРіСѓСЂ
    bool is_drawing;        // СЂРёСЃСѓРµРј Р»Рё СЃРµР№С‡Р°СЃ
    bool drawing_shape;     // СЂРёСЃСѓРµРј Р»Рё С„РёРіСѓСЂСѓ
    Canvas* temp_canvas; // РґР»СЏ СЂРёСЃРѕРІР°РЅРёСЏ С„РёРіСѓСЂ РєР°РЅРІР°СЃ
} Editor;

#endif
