#include "types.h"
#include "constants.h"
#include <SDL.h>
#include <stdio.h>
#include <SDL_ttf.h>
#include "functions.h"

#define COLOR_RENDER_R 181
#define COLOR_RENDER_G 101
#define COLOR_RENDER_B 167
#define COLOR_RENDER_A 255

#define COLOR_LINE_R 0
#define COLOR_LINE_G 0
#define COLOR_LINE_B 0
#define COLOR_LINE_A 255

TTF_Font* font_button = NULL;
TTF_Font* font_block = NULL;

SDL_Color color_render = { .r = COLOR_RENDER_R, .g = COLOR_RENDER_G, .b = COLOR_RENDER_B, .a = COLOR_RENDER_A };
SDL_Color color_line = { .r = COLOR_LINE_R, .g = COLOR_LINE_G, .b = COLOR_LINE_B, .a = COLOR_LINE_A };

void draw_first(SDL_Renderer* ren) {
    SDL_Color c = color_render;
    SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, c.a);
    SDL_RenderClear(ren);
}

void init_fonts(void) {
    const char* mac_font = "/System/Library/Fonts/Supplemental/Arial.ttf";
    if (!font_button) {
        font_button = TTF_OpenFont(mac_font, 18);
        if (!font_button) {
            // Запасной системный шрифт Mac
            font_button = TTF_OpenFont("/System/Library/Fonts/Helvetica.ttc", 18);
        }
    }
    if (!font_block) {
        font_block = TTF_OpenFont(mac_font, 18);
        if (!font_block) {
            font_block = TTF_OpenFont("/System/Library/Fonts/Helvetica.ttc", 18);
        }
    }

    if (!font_button) {
        printf("Failed to load font: %s\n", TTF_GetError());
    }
}

void close_fonts(void) {
    if (font_button) TTF_CloseFont(font_button);
    if (font_block) TTF_CloseFont(font_block);
    font_button = NULL;
    font_block = NULL;
}

void draw_text(SDL_Renderer* ren, const char* text, int x, int y, int width, int height, SDL_Color color, TTF_Font* font) {
    if (!text || !strcmp(text, "-1") || strlen(text) == 0 || !strcmp(text, " ")) {
        return;
    }

    if (!font) {
        return;
    }

    SDL_Surface* surf = TTF_RenderText_Blended(font, text, color);
    if (!surf) return;

    SDL_Texture* tex = SDL_CreateTextureFromSurface(ren, surf);
    if (!tex) {
        SDL_FreeSurface(surf);
        return;
    }

    int text_width = 0, text_height = 0;
    TTF_SizeText(font, text, &text_width, &text_height);

    int new_x = x + (width - text_width) / 2;
    int new_y = y + (height - text_height) / 2;

    SDL_Rect dst = { new_x, new_y, surf->w, surf->h };
    SDL_RenderCopy(ren, tex, NULL, &dst);

    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
}

void draw_button(SDL_Renderer* ren, Button button, bool focused) {
    bool is_color = (button.name[0] == '\0' || strcmp(button.name, " ") == 0);
    bool is_service_button_b = is_service_button(button.hidden_name);

    SDL_Color c, tc;

    if (is_color || !focused || is_service_button_b) {
        c = button.color;
        tc = button.highlight_color;
    } else {
        c = button.highlight_color;
        tc = button.color;
    }

    SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);

    SDL_Rect buttonRect = {
        button.position.x,
        button.position.y,
        button.size.width,
        button.size.height
    };

    SDL_RenderFillRect(ren, &buttonRect);

    // Рамка вокруг кнопки
    SDL_SetRenderDrawColor(ren, button.highlight_color.r, button.highlight_color.g, button.highlight_color.b, 255);
    SDL_RenderDrawRect(ren, &buttonRect);

    if (is_color && button.focused) {
        draw_text(ren, "o", button.position.x, button.position.y, button.size.width, button.size.height, tc, font_button);
    } else {
        draw_text(ren, button.name, button.position.x, button.position.y, button.size.width, button.size.height, tc, font_button);
    }
}

void draw_buttons(SDL_Renderer* ren, ButtonList buttons, int focused, SDL_Color c) {
    for (int i = 0; i < buttons.count; i++) {
        draw_button(ren, buttons.buttons[i], buttons.buttons[i].focused);
    }
}

void make_window(SDL_Window* AppWindow, SDL_Renderer* ren, Window window) {
    SDL_Color c = window.color;
    SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);
    SDL_RenderClear(ren);
}

void show_window(SDL_Renderer* ren) {
    SDL_RenderPresent(ren);
}

void draw_meow(Canvas* canvas, Editor* editor, int x, int y) {
    int canvas_x = x - CANVAS_X;
    int canvas_y = y - CANVAS_Y;

    if (canvas_x < 0 || canvas_x >= canvas->width || canvas_y < 0 || canvas_y >= canvas->height) {
        return;
    }

    int half = editor->size / 2;
    if (editor->tool == 0) {
        for (int dx = -half; dx <= half; dx++) {
            for (int dy = -half; dy <= half; dy++) {
                canvas_draw_pixel(canvas, canvas_x + dx, canvas_y + dy, editor->color);
            }
        }
    } else if (editor->tool == 1) {
        for (int dx = -half; dx <= half; dx++) {
            for (int dy = -half; dy <= half; dy++) {
                canvas_draw_pixel(canvas, canvas_x + dx, canvas_y + dy, (SDL_Color){ 255, 255, 255, 255 });
            }
        }
    }
}
