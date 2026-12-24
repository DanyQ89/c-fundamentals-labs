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
    if (!font_button) {
        font_button = TTF_OpenFont("C:/Windows/Fonts/Arial.ttf", 18);
    }
    if (!font_block) {
        font_block = TTF_OpenFont("C:/Windows/Fonts/Arial.ttf", 18);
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

    if (!strcmp(text, "-1")) {
        return;
    }

    if (!font) {
        init_fonts();
        if (!font) return;
    }

    SDL_Surface* surf = TTF_RenderText_Blended(font, text, color);
    if (!surf) return;

    SDL_Texture* tex = SDL_CreateTextureFromSurface(ren, surf);
    if (!tex) {
        SDL_FreeSurface(surf);
        return;
    }

    int new_x, new_y;
    int text_width, text_height;
    TTF_SizeText(font, text, &text_width, &text_height);

    new_x = x + (width - text_width) / 2;
    new_y = y + (height - text_height) / 2;

    SDL_Rect dst = { new_x, new_y, surf->w, surf->h };
    SDL_RenderCopy(ren, tex, NULL, &dst);

    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
}


void draw_button(SDL_Renderer* ren, Button button, bool focused) {

    bool is_color = button.name[0] == '\0';
    bool is_service_button_b = is_service_button(button.hidden_name);

    SDL_Color c, tc;

    if (is_color || !focused || is_service_button_b) {
        c = button.color;
        tc = button.highlight_color;
    }
    else if (focused) {
        c = button.highlight_color;
        tc = button.color;
    }

    SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, c.a);

    int width_b = button.size.width, height_b = button.size.height;

    SDL_Rect buttonRect =
    {
        button.position.x,
        button.position.y,
        width_b,
        height_b
    };

    SDL_RenderFillRect(ren, &buttonRect);
    
    if (is_color && button.focused) {
        draw_text(ren, "o", button.position.x, button.position.y, width_b, height_b, tc, font_button);

    }
    else {
        draw_text(ren, button.name, button.position.x, button.position.y, width_b, height_b, tc, font_button);
    }

}


void draw_buttons(SDL_Renderer* ren, ButtonList buttons, int focused, SDL_Color c) {
    SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);
    SDL_RenderClear(ren);

    for (int i = 0; i < buttons.count; i++) {
        draw_button(ren, buttons.buttons[i], buttons.buttons[i].focused);
    }

}





void make_window(SDL_Window* AppWindow, SDL_Renderer* ren, Window window) {
    SDL_Color c = window.color;

    SDL_SetWindowPosition(AppWindow, window.position.x, window.position.y);
    SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 0);
    SDL_RenderClear(ren);
    //SDL_RenderPresent(ren);
}

void show_window(SDL_Renderer* ren) {
    SDL_RenderPresent(ren);
}

void draw_editor(Canvas* canvas, Editor* editor, int x, int y) {


    int canvas_x = x - CANVAS_X;
    int canvas_y = y - CANVAS_Y;

    if (canvas_x < 0 || canvas_x >= canvas->width || canvas_y < 0 || canvas_y >= canvas->height) {
        printf("OUT OF BOUNDS! canvas_x=%d, canvas_y=%d\n", canvas_x, canvas_y);
        return;
    }




    if (editor->tool == 0) {
        for (int dx = -editor->size / 2; dx <= editor->size / 2; dx++) {
            for (int dy = -editor->size / 2; dy <= editor->size / 2; dy++) {
                canvas_draw_pixel(canvas, canvas_x + dx, canvas_y + dy, editor->color);
            }
        }
    }
    else if (editor->tool == 1) {
        for (int dx = -editor->size / 2; dx <= editor->size / 2; dx++) {
            for (int dy = -editor->size / 2; dy <= editor->size / 2; dy++) {
                canvas_draw_pixel(canvas, canvas_x + dx, canvas_y + dy, (SDL_Color) { 255, 255, 255, 255 });
            }
        }
    }

}

