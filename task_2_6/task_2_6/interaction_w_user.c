#include <SDL.h>
#include <math.h>
#include "constants.h"
#include "types.h"
#include "functions.h"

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
    editor.color = (SDL_Color){ 0, 0, 0, 255 };

    if (menu.buttons_list.count > 13) {
        menu.buttons_list.buttons[13].focused = 1;
    }
    Canvas* canvas = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT);

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_MOUSEMOTION) {
                now_x = event.motion.x;
                now_y = event.motion.y;

                // Карандаш и ластик
                if (event.motion.state & SDL_BUTTON_LMASK) {
                    if (now_x >= CANVAS_X && now_x <= CANVAS_X + CANVAS_WIDTH &&
                        now_y >= CANVAS_Y && now_y <= CANVAS_Y + CANVAS_HEIGHT) {
                        if (editor.tool == 0 || editor.tool == 1) {
                            draw_meow(canvas, &editor, now_x, now_y);
                        }
                    }
                }

                // Резиновая нить фигур
                if (editor.drawing_shape && (editor.tool >= 2 && editor.tool <= 4)) {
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

                now_name = find_button(&canvas, &editor, event.button.x, event.button.y, &menu);
                if (strcmp(now_name, "None") != 0) {
                    // Клик пришелся по кнопке
                } else if (mx >= 0 && mx < canvas->width && my >= 0 && my < canvas->height) {
                    if (editor.tool >= 2 && editor.tool <= 4) {
                        if (!editor.drawing_shape) {
                            editor.start_x = mx;
                            editor.start_y = my;
                            editor.drawing_shape = true;
                            if (editor.temp_canvas) canvas_free(editor.temp_canvas);
                            editor.temp_canvas = canvas_create(canvas->width, canvas->height);
                            memcpy(editor.temp_canvas->surface->pixels, canvas->surface->pixels,
                                   canvas->width * canvas->height * sizeof(Uint32));
                        } else {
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
                } else {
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

        // Порядок отрисовки: Очистка фона -> Кнопки -> Холст -> Вывод на экран
        SDL_SetRenderDrawColor(ren, menu.window.color.r, menu.window.color.g, menu.window.color.b, 255);
        SDL_RenderClear(ren);

        draw_buttons(ren, menu.buttons_list, -1, menu.window.color);
        canvas_render(ren, canvas);

        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }

    if (editor.temp_canvas) canvas_free(editor.temp_canvas);
    canvas_free(canvas);
    return NULL;
}
