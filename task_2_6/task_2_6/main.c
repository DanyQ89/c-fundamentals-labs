#include <stdio.h>
#include <SDL.h>
#include <SDL_ttf.h>
#include "types.h"
#include "constants.h"
#include "functions.h"

App SystemOpen(void) {
    App app = { NULL, NULL };

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL init error: %s\n", SDL_GetError());
        return app;
    }

    app.window = SDL_CreateWindow(
        "Meow meow",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        0
    );

    Uint32 render_flags = SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC;
    app.renderer = SDL_CreateRenderer(app.window, -1, render_flags);

    if (app.window == NULL || app.renderer == NULL) {
        printf("Ошибка при создании окна или рендера\n");
        return app;
    }
    return app;
}

void SystemClose(SDL_Renderer* render, SDL_Window* window) {
    close_fonts();
    TTF_Quit();
    if (render) SDL_DestroyRenderer(render);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

int main(int argc, char* argv[]) {
    if (TTF_Init() == -1) {
        printf("TTF_Init Error: %s\n", TTF_GetError());
        return 1;
    }

    init_fonts();
    App app = SystemOpen();

    // Проверяем оба возможных пути к конфигу меню
    char* menu_main_filename = "../task_2_6/menu_main.txt";
    FILE* check = fopen(menu_main_filename, "r");
    if (!check) {
        menu_main_filename = "./menu_main.txt";
    } else {
        fclose(check);
    }

    Menu main_menu = SystemInitialise(menu_main_filename);

    SystemUpdate(app.window, app.renderer, main_menu);

    SystemRelease(&main_menu);
    SystemClose(app.renderer, app.window);

    return 0;
}
