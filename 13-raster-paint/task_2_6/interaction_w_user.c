#include <SDL.h>
#include "constants.h"
#include "types.h"
#include "functions.h"
#include <math.h>

Command_pressed get_command(const Uint8* keystate) {
    Command_pressed cmd = { 0 };
    cmd.left = keystate[LEFT];
    cmd.right = keystate[RIGHT];
    cmd.up = keystate[UP];
    cmd.down = keystate[DOWN];
    cmd.enter = keystate[ENTER];
    cmd.quit = keystate[QUIT];
    return cmd;
}

char* SystemUpdate(SDL_Window* window, SDL_Renderer* ren, Menu menu) {
    bool running = true;
    SDL_Event event = { 0 };
    int now_x = 0, now_y = 0;
    char* now_name = "\0";
    Editor editor = { 0 };
    editor.tool = 0;
    editor.size = 1;
    editor.color = (SDL_Color){ 0,0,0,255 };

    menu.buttons_list.buttons[13].focused = 1;
    Canvas* canvas = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT);

    make_window(window, ren, menu.window);

    ButtonList buttons = menu.buttons_list;
    draw_buttons(ren, buttons, -1, menu.window.color);
    canvas_render(ren, canvas);

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_MOUSEMOTION) {
                now_x = event.motion.x;
                now_y = event.motion.y;

                // РєР°СЂР°РЅРґР°С€ Рё Р»Р°СЃС‚РёРє 
                if (event.motion.state & SDL_BUTTON_LMASK) {
                    if (now_x >= CANVAS_X && now_x <= CANVAS_X + CANVAS_WIDTH &&
                        now_y >= CANVAS_Y && now_y <= CANVAS_Y + CANVAS_HEIGHT) {
                        if (editor.tool == 0 || editor.tool == 1) {
                            draw_editor(canvas, &editor, now_x, now_y);
                        }
                    }
                }

                // СЂРµР·РёРЅРѕРІР°СЏ РЅРёС‚СЊ РґР»СЏ С„РёРіСѓСЂ 
                if (editor.drawing_shape && (editor.tool >= 2 && editor.tool <= 4)) {
                    // СЃС‡РёС‚Р°РµРј РєРѕРѕСЂРґРёРЅР°С‚С‹ РѕС‚РЅРѕСЃРёС‚РµР»СЊРЅРѕ РєРѕРѕСЂРґРёРЅР°С‚ РєР°РЅРІР°СЃР°
                    int mx = event.motion.x - CANVAS_X;
                    int my = event.motion.y - CANVAS_Y;
                    if (mx >= 0 && mx < canvas->width && my >= 0 && my < canvas->height) {
                        if (editor.temp_canvas) {
                            memcpy(canvas->surface->pixels, editor.temp_canvas->surface->pixels,
                                canvas->width * canvas->height * sizeof(Uint32));
                        }
                        switch (editor.tool) {
                        case 2:
                            canvas_draw_line(canvas, editor.start_x, editor.start_y, mx, my, editor.color);
                            break;
                        case 3:
                            canvas_draw_rect(canvas, editor.start_x, editor.start_y, mx, my, editor.color);
                            break;
                        case 4: {
                            int radius = (int)hypot(mx - editor.start_x, my - editor.start_y);
                            canvas_draw_circle(canvas, editor.start_x, editor.start_y, radius, editor.color);
                            break;
                        }
                        }
                    }
                }
            }

            if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                int mx = event.button.x - CANVAS_X;
                int my = event.button.y - CANVAS_Y;

                // СЃРЅР°С‡Р°Р»Р° РїСЂРѕРІРµСЂСЏРµРј РєРЅРѕРїРєРё РјРµРЅСЋ
                now_name = find_button(&canvas, &editor, event.button.x, event.button.y, &menu);
                if (strcmp(now_name, "None") != 0) {
                    buttons = menu.buttons_list;
                    draw_buttons(ren, buttons, -1, menu.window.color);
                }
                // СЂРёСЃРѕРІР°РЅРёРµ РІРЅСѓС‚СЂРё С…РѕР»СЃС‚Р°
                else if (mx >= 0 && mx < canvas->width && my >= 0 && my < canvas->height) {
                    if (editor.tool >= 2 && editor.tool <= 4) {
                        if (!editor.drawing_shape) { // РїРµСЂРІС‹Р№ РєР»РёРє РјС‹С€Рё
                            
                            editor.start_x = mx;
                            editor.start_y = my;
                            editor.drawing_shape = true;
                            if (editor.temp_canvas) canvas_free(editor.temp_canvas);
                            editor.temp_canvas = canvas_create(canvas->width, canvas->height);
                            memcpy(editor.temp_canvas->surface->pixels, canvas->surface->pixels,
                                canvas->width * canvas->height * sizeof(Uint32)); // РїРµСЂРµРЅРѕСЃРёРј РІСЃРµ РїРёРєСЃРµР»Рё РЅР° РЅРѕРІС‹Р№ РєР°РЅРІР°СЃ Рё СЂРёСЃСѓРµРј РЅР° РЅРµРј
                        }
                        else { // РІС‚РѕСЂРѕР№ РєР»РёРє, С„РёРєСЃРёСЂСѓРµРј С„РёРіСѓСЂСѓ
                            int end_x = mx;
                            int end_y = my;
                            int radius = (int)hypot(end_x - editor.start_x, end_y - editor.start_y);
                            switch (editor.tool) {
                            case 2:
                                canvas_draw_line(canvas, editor.start_x, editor.start_y, end_x, end_y, editor.color);
                                break;
                            case 3:
                                canvas_draw_rect(canvas, editor.start_x, editor.start_y, end_x, end_y, editor.color);
                                break;
                            case 4:
                                canvas_draw_circle(canvas, editor.start_x, editor.start_y, radius, editor.color);
                                break;
                            }
                            editor.drawing_shape = false;
                            if (editor.temp_canvas) {
                                canvas_free(editor.temp_canvas);
                                editor.temp_canvas = NULL;
                            }
                        }
                    }
                }
                else { // РєР»РёРє РІРЅРµ С…РѕР»СЃС‚Р° вЂ“ СЃР±СЂРѕСЃ СЂРµР¶РёРјР° С„РёРіСѓСЂС‹
                    if (editor.drawing_shape) {
                        editor.drawing_shape = false;
                        if (editor.temp_canvas) {
                            canvas_free(editor.temp_canvas);
                            editor.temp_canvas = NULL;
                        }
                    }
                }
            }

            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == QUIT) running = false;
        }

        canvas_render(ren, canvas);
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }

    canvas_free(canvas);
    return NULL;
}
