#include <stdio.h>
#include <SDL.h>
#include <SDL_ttf.h>
#include "types.h"
#include "constants.h"
#include "functions.h"

App SystemOpen() {
    App app = { NULL, NULL };

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL init error: %s\n", SDL_GetError());
        return app;
    }



    // РѕРєРЅРѕ

    app.window = SDL_CreateWindow(
        "Meow meow",
        //SDL_WINDOWPOS_CENTERED,
        //SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        0
    );

    // СЃРѕР·РґР°РµС‚ РґР»СЏ СѓСЃРєРѕСЂРµРЅРёСЏ СЂР°Р±РѕС‚С‹ РѕРєРЅР° Рё РїРѕРєР°Р·С‹РІР°РµС‚ РµРіРѕ
    Uint32 render_flags = SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC;
    //Uint32 render_flags = SDL_RENDERER_PRESENTVSYNC;

    app.renderer = SDL_CreateRenderer(app.window, -1,
        render_flags);

    if (app.window == NULL || app.renderer == NULL) {
        printf("РћС€РёР±РєР° РїСЂРё СЃРѕР·РґР°РЅРёРё С„Р°Р№Р»Р°");
        return app;
    }
    return app;
}

void SystemClose(SDL_Renderer* render, SDL_Window* window) {
    TTF_Quit();
    SDL_DestroyRenderer(render);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main() {
    char* menu_main_filename = "./menu_main.txt";

    
    if (TTF_Init() == -1) {
        printf("TTF_Init Error: %s\n", TTF_GetError());
        return 1;
    }

    init_fonts();
    App app = SystemOpen();


    Menu main_menu = SystemInitialise(menu_main_filename);

    SystemUpdate(app.window, app.renderer, main_menu);

    SystemRelease(&main_menu);

    return 0;
}
