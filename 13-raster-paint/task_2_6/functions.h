#pragma once
#include "types.h"
#include <SDL_ttf.h>

//main
App SystemOpen(void);
void SystemClose(SDL_Renderer* render, SDL_Window* window);


// draw
// Р¤СѓРЅРєС†РёРё СѓРїСЂР°РІР»РµРЅРёСЏ С€СЂРёС„С‚Р°РјРё
void init_fonts(void);
void close_fonts(void);
// Р‘Р°Р·РѕРІС‹Рµ С„СѓРЅРєС†РёРё СЂРёСЃРѕРІР°РЅРёСЏ
void draw_first(SDL_Renderer* ren);
void draw_text(SDL_Renderer* ren, const char* text, int x, int y, int width, int height, SDL_Color color, TTF_Font* font);
void draw_button(SDL_Renderer* ren, Button button, bool focused);
void draw_buttons(SDL_Renderer* ren, ButtonList buttons, int focused, SDL_Color c);
void draw_editor(Canvas* canvas, Editor* editor, int x, int y);
// Р¤СѓРЅРєС†РёРё СѓРїСЂР°РІР»РµРЅРёСЏ РѕРєРЅРѕРј
void make_window(SDL_Window* AppWindow, SDL_Renderer* ren, Window window);
void show_window(SDL_Renderer* ren);


// interaction
Command_pressed get_command(const Uint8* keystate);
char* SystemUpdate(SDL_Window* window, SDL_Renderer* ren, Menu menu);

//parsing
void SystemRelease(Menu* menu);
Menu SystemInitialise(char* filename);

//logic
int is_service_button(const char* name);
int is_exclusive_button(const char* name);
int is_color_button(const char* name);
void clear_all_focus(Menu* menu, int except_index, bool colors);
char* find_button(Canvas** canvas, Editor* editor, int x, int y, Menu* menu);

//canvas 
Canvas* canvas_create(int width, int height);
void canvas_free(Canvas* canvas);
void canvas_draw_pixel(Canvas* canvas, int x, int y, SDL_Color color);
void canvas_draw_line(Canvas* canvas, int x1, int y1, int x2, int y2, SDL_Color color);
void canvas_draw_rect(Canvas* canvas, int x1, int y1, int x2, int y2, SDL_Color color);
void canvas_draw_circle(Canvas* canvas, int cx, int cy, int radius, SDL_Color color);
int canvas_save(Canvas* canvas, const char* filename);
Canvas* canvas_load(const char* filename);
void canvas_render(SDL_Renderer* ren, Canvas* canvas);


