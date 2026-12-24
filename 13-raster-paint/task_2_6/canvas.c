#include "types.h"
#include "constants.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL.h>

Canvas* canvas_create(int width, int height) {
    Canvas* canvas = (Canvas*)malloc(sizeof(Canvas));
    canvas->width = width;
    canvas->height = height;
    canvas->surface = SDL_CreateRGBSurface(0, width, height, 32, 0, 0, 0, 0);
    canvas->texture = NULL;

    SDL_FillRect(canvas->surface, NULL, SDL_MapRGB(canvas->surface->format, 255, 255, 255));

    return canvas;
}

void canvas_free(Canvas* canvas) {
    if (canvas) {
        if (canvas->surface) SDL_FreeSurface(canvas->surface);
        if (canvas->texture) SDL_DestroyTexture(canvas->texture);
        free(canvas);
    }
}

void canvas_draw_pixel(Canvas* canvas, int x, int y, SDL_Color color) {

    if (x >= 0 && x < canvas->width && y >= 0 && y < canvas->height) {
        Uint32 pixel = SDL_MapRGB(canvas->surface->format, color.r, color.g, color.b);
        Uint32* pixels = (Uint32*)canvas->surface->pixels;
        pixels[y * canvas->width + x] = pixel;
    }
}

void canvas_draw_line(Canvas* canvas, int x1, int y1, int x2, int y2, SDL_Color color) { // Р°Р»РіРѕСЂРёС‚Рј Р‘СЂРµР·РµРЅС…РµРјР°
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    // РЅР°РїСЂР°РІР»РµРЅРёРµ РґРІРёР¶РµРЅРёСЏ СЃРјРѕС‚СЂРёРј: 1 = РІРїСЂР°РІРѕ, -1 = РІР»РµРІРѕ
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    int x = x1, y = y1;
    while (1) {
        canvas_draw_pixel(canvas, x, y, color);
        if (x == x2 && y == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x += sx; }
        if (e2 < dx) { err += dx; y += sy; }
    }
}

void canvas_draw_rect(Canvas* canvas, int x1, int y1, int x2, int y2, SDL_Color color) { 
    int min_x = (x1 < x2) ? x1 : x2;
    int max_x = (x1 > x2) ? x1 : x2;
    int min_y = (y1 < y2) ? y1 : y2;
    int max_y = (y1 > y2) ? y1 : y2;

    for (int x = min_x; x <= max_x; x++) {
        canvas_draw_pixel(canvas, x, min_y, color);
        canvas_draw_pixel(canvas, x, max_y, color);
    }
    for (int y = min_y; y <= max_y; y++) {
        canvas_draw_pixel(canvas, min_x, y, color);
        canvas_draw_pixel(canvas, max_x, y, color);
    }
}



void canvas_draw_circle(Canvas* canvas, int cx, int cy, int radius, SDL_Color color) {
    for (int x = -radius; x <= radius; x++) {
        for (int y = -radius; y <= radius; y++) {
            if (abs((x * x + y * y) - (radius * radius)) <= 5) { 
                canvas_draw_pixel(canvas, cx + x, cy + y, color);
            }
        }
    }
}

int canvas_save(Canvas* canvas, const char* filename) {
    SDL_Surface* surface = canvas->surface;
    return SDL_SaveBMP(surface, filename);
}

Canvas* canvas_load(const char* filename) {
    SDL_Surface* surface = SDL_LoadBMP(filename);
    if (!surface) return NULL;

    // РєРѕРЅРІРµСЂС‚РёСЂСѓРµРј РІ 32-Р±РёС‚РЅС‹Р№ С„РѕСЂРјР°С‚ СЃ Р°Р»СЊС„Р°-РєР°РЅР°Р»РѕРј
    SDL_Surface* converted = SDL_CreateRGBSurface(0, surface->w, surface->h, 32,
        0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
    SDL_BlitSurface(surface, NULL, converted, NULL);
    SDL_FreeSurface(surface);
    surface = converted;

    Canvas* canvas = (Canvas*)malloc(sizeof(Canvas));
    canvas->width = surface->w;
    canvas->height = surface->h;
    canvas->surface = surface;
    canvas->texture = NULL;

    return canvas;
}

void canvas_render(SDL_Renderer* ren, Canvas* canvas) {
    SDL_Rect canvas_rect = { CANVAS_X, CANVAS_Y, CANVAS_WIDTH, CANVAS_HEIGHT };

    if (canvas->texture) {
        SDL_DestroyTexture(canvas->texture);
        canvas->texture = NULL;
    }
    canvas->texture = SDL_CreateTextureFromSurface(ren, canvas->surface);

    SDL_RenderCopy(ren, canvas->texture, NULL, &canvas_rect);
}
