#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <SDL.h>

#include "types.h"
#include "constants.h"
#include "functions.h"

char* open_file_dialog(void) {
    const char* cmd = "osascript -e 'POSIX path of (choose file of type {\"bmp\"} with prompt \"Select BMP file\")' 2>/dev/null";
    FILE* fp = popen(cmd, "r");
    if (!fp) {
        return NULL;
    }

    char buffer[1024];
    if (fgets(buffer, sizeof(buffer), fp) != NULL) {
        pclose(fp);
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strlen(buffer) == 0) {
            return NULL;
        }
        char* result = (char*)malloc(strlen(buffer) + 1);
        if (result) {
            strcpy(result, buffer);
        }
        return result;
    }

    pclose(fp);
    return NULL;
}

char* save_file_dialog(void) {
    const char* cmd = "osascript -e 'POSIX path of (choose file name default name \"drawing.bmp\" with prompt \"Save BMP file\")' 2>/dev/null";
    FILE* fp = popen(cmd, "r");
    if (!fp) {
        return NULL;
    }

    char buffer[1024];
    if (fgets(buffer, sizeof(buffer), fp) != NULL) {
        pclose(fp);
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strlen(buffer) == 0) {
            return NULL;
        }
        char* result = (char*)malloc(strlen(buffer) + 1);
        if (result) {
            strcpy(result, buffer);
        }
        return result;
    }

    pclose(fp);
    return NULL;
}

int is_service_button(const char* name) {
    if (strcmp(name, "New") == 0 ||
        strcmp(name, "Open") == 0 ||
        strcmp(name, "Save") == 0 ||
        strcmp(name, "Pencil") == 0 ||
        strcmp(name, "Eraser") == 0) {
        return 1;
    }
    return 0;
}

int is_exclusive_button(const char* name) {
    if (strcmp(name, "1px") == 0 || strcmp(name, "3px") == 0 ||
        strcmp(name, "5px") == 0 || strcmp(name, "7px") == 0) {
        return 1;
    }
    if (strcmp(name, "E1px") == 0 || strcmp(name, "E3px") == 0 ||
        strcmp(name, "E5px") == 0 || strcmp(name, "E7px") == 0) {
        return 1;
    }
    if (strcmp(name, "Line") == 0 || strcmp(name, "Rect") == 0 || strcmp(name, "Circle") == 0) {
        return 1;
    }
    if (strcmp(name, "Fill") == 0) {
        return 1;
    }
    return 0;
}

int is_color_button(const char* name) {
    return (strcmp(name, "Red") == 0 || strcmp(name, "Orange") == 0 ||
            strcmp(name, "Yellow") == 0 || strcmp(name, "Green") == 0 ||
            strcmp(name, "Cyan") == 0 || strcmp(name, "Blue") == 0 ||
            strcmp(name, "Purple") == 0 || strcmp(name, "Black") == 0 ||
            strcmp(name, "White") == 0);
}

void clear_all_focus(Menu* menu, int except_index, bool colors) {
    for (int i = 0; i < menu->buttons_list.count; i++) {
        char* hname = menu->buttons_list.buttons[i].hidden_name;
        if (!colors && is_exclusive_button(hname)) {
            menu->buttons_list.buttons[i].focused = false;
        } else if (colors && is_color_button(hname)) {
            menu->buttons_list.buttons[i].focused = false;
        }
    }
}

char* find_button(Canvas** canvas, Editor* editor, int x, int y, Menu* menu) {
    int lenn = menu->buttons_list.count;

    for (int i = 0; i < lenn; i++) {
        Button button = menu->buttons_list.buttons[i];

        if (button.position.x <= x &&
            (button.position.x + button.size.width) >= x &&
            (button.position.y + button.size.height) >= y &&
            button.position.y <= y) {

            clear_all_focus(menu, i, is_color_button(button.hidden_name));

            menu->buttons_list.buttons[i].focused = !menu->buttons_list.buttons[i].focused;

            const char* name = button.hidden_name;

            if ((strcmp(name, "Pencil") == 0) || (strcmp(name, "Eraser") == 0)) {
                return "NULL";
            }

            if (strcmp(name, "1px") == 0) {
                editor->size = 1;
                editor->tool = 0;
            } else if (strcmp(name, "3px") == 0) {
                editor->size = 3;
                editor->tool = 0;
            } else if (strcmp(name, "5px") == 0) {
                editor->size = 5;
                editor->tool = 0;
            } else if (strcmp(name, "7px") == 0) {
                editor->size = 7;
                editor->tool = 0;
            } else if (strcmp(name, "E1px") == 0) {
                editor->size = 1;
                editor->tool = 1;
            } else if (strcmp(name, "E3px") == 0) {
                editor->size = 3;
                editor->tool = 1;
            } else if (strcmp(name, "E5px") == 0) {
                editor->size = 5;
                editor->tool = 1;
            } else if (strcmp(name, "E7px") == 0) {
                editor->size = 7;
                editor->tool = 1;
            } else if (strcmp(name, "Pencil") == 0) {
                editor->tool = 0;
            } else if (strcmp(name, "Eraser") == 0) {
                editor->tool = 1;
            } else if (strcmp(name, "Line") == 0) {
                editor->tool = 2;
            } else if (strcmp(name, "Rect") == 0) {
                editor->tool = 3;
            } else if (strcmp(name, "Circle") == 0) {
                editor->tool = 4;
            } else if (strcmp(name, "Fill") == 0) {
                editor->tool = 5;
            } else if (strcmp(name, "Red") == 0) {
                editor->color = (SDL_Color){ 255, 0, 0, 255 };
            } else if (strcmp(name, "Orange") == 0) {
                editor->color = (SDL_Color){ 255, 165, 0, 255 };
            } else if (strcmp(name, "Yellow") == 0) {
                editor->color = (SDL_Color){ 255, 255, 0, 255 };
            } else if (strcmp(name, "Green") == 0) {
                editor->color = (SDL_Color){ 0, 255, 0, 255 };
            } else if (strcmp(name, "Cyan") == 0) {
                editor->color = (SDL_Color){ 0, 255, 255, 255 };
            } else if (strcmp(name, "Blue") == 0) {
                editor->color = (SDL_Color){ 0, 0, 255, 255 };
            } else if (strcmp(name, "Purple") == 0) {
                editor->color = (SDL_Color){ 128, 0, 128, 255 };
            } else if (strcmp(name, "Black") == 0) {
                editor->color = (SDL_Color){ 0, 0, 0, 255 };
            } else if (strcmp(name, "White") == 0) {
                editor->color = (SDL_Color){ 255, 255, 255, 255 };
            } else if (strcmp(name, "New") == 0) {
                *canvas = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT);
                editor->tool = 0;
                editor->size = 1;
                editor->color = (SDL_Color){ 0, 0, 0, 255 };
                editor->is_drawing = 0;
                editor->drawing_shape = 0;
                editor->start_x = 0;
                editor->start_y = 0;
                editor->end_x = 0;
                editor->end_y = 0;
            } else if (strcmp(name, "Save") == 0) {
                char* filename = save_file_dialog();
                if (filename) {
                    canvas_save(*canvas, filename);
                    free(filename);
                }
            } else if (strcmp(name, "Open") == 0) {
                char* filename = open_file_dialog();
                if (filename) {
                    canvas_free(*canvas);
                    *canvas = canvas_load(filename);
                    if (!*canvas) {
                        *canvas = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT);
                    }

                    editor->tool = 0;
                    editor->size = 1;
                    editor->color = (SDL_Color){ 0, 0, 0, 255 };
                    editor->is_drawing = 0;
                    editor->drawing_shape = 0;
                    editor->start_x = 0;
                    editor->start_y = 0;
                    editor->end_x = 0;
                    editor->end_y = 0;

                    free(filename);
                }
            }

            return (char*)name;
        }
    }

    return "None";
}
