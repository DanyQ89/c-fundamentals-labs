#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <assert.h>
#include <windows.h>
#include <locale.h>
#include "types.h"
#include <SDL.h>
#include <stdlib.h>
#include "constants.h"
#include "functions.h"

char* trim(char* str) {
	if (str == NULL) {
		return NULL;
	}

	while (*str && (*str == ' ' || *str == '\t')) {
		str++;
	}

	return str;
}


Menu SystemInitialise(char* filename) {

	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		Menu empty = { 0 };
		printf("file is empty");
		return empty;
	}

	char line[256];
	char* eq = "=";
	char* comma = ",";
	char* none = "";
	// РёРЅРёС†РёР°Р»РёР·РёСЂРѕРІР°С‚СЊ РјРѕР¶РЅРѕ Рё С‚Р°Рє Рё memset
	Menu menu = { 0 };
	ButtonList buttons_list = { 0 };


	while (fgets(line, sizeof(line), file)) {
		printf("%s", line);
		// РїРѕРёСЃРє РїРµСЂРІРѕРіРѕ РІС…РѕР¶РґРµРЅРёСЏ РІ СЃС‚СЂРѕРєСѓ Рё Р·Р°РјРµРЅР° РЅСѓР»РµРј
		line[strcspn(line, "\n")] = 0;

		// РїСЂРё СЃРѕРІРїР°РґРµРЅРёРё СЃС‚СЂРѕРє РІС‹РґР°РµС‚ 0
		if (!strcmp(line, "MenuBegin")) {

			while (fgets(line, sizeof(line), file)) {
				line[strcspn(line, "\n")] = 0;

				if (!strcmp(line, "MenuEnd")) {
					menu.buttons_list = buttons_list;
					fclose(file);

					return menu;
				}

				if (!strcmp(line, "WindowBegin")) {
					Window window;

					// РѕС‡РёС‰Р°РµС‚ РїР°РјСЏС‚СЊ РІ РѕРєРЅРµ 
					memset(&window, 0, sizeof(Window));

					while (fgets(line, sizeof(line), file)) {
						line[strcspn(line, "\n")] = 0;


						if (!strcmp(line, "WindowEnd")) {
							menu.window = window;
							break;
						}
						char* context = NULL;
						char* key = trim(strtok_s(line, eq, &context));
						char* value = trim(strtok_s(NULL, none, &context));

						if (!strcmp(key, "Position")) {
							// РєСѓРґР° РєРѕРїРёСЂРѕРІР°С‚СЊ, СѓРєР°Р·Р°С‚РµР»СЊ РЅР° РЅРѕРІСѓСЋ СЃС‚СЂРѕРєСѓ С‚.Рµ. СЃС‚СЂРѕРєСѓ СЃРѕ СЃРґРІРёРіРѕРј, РґР»РёРЅР° РЅРѕРІРѕР№ СЃС‚СЂРѕРєРё + РЅСѓР»РµРІРѕР№ СЌР»РµРјРµРЅС‚
							memmove(value, value + 1, strlen(value + 1) + 1);

							// СЃРґРІРёРіР°РµРј РЅР° СЌР»РµРјРµРЅС‚ РІР»РµРІРѕ Рё СЃС‚Р°РІРёРј С‚СѓРґР° РЅРѕР»СЊ, С‡С‚РѕР±С‹ СЃС‚СЂРѕРєРё РІРёРґРµР»Рё РєРѕРЅРµС† С‚Р°Рј
							value[strlen(value) - 1] = '\0';

							char* pos_context = NULL;
							int x, y;
							x = atoi(strtok_s(value, comma, &pos_context));
							y = atoi(strtok_s(NULL, none, &pos_context));

							window.position.x = x;
							window.position.y = y;


						}

						if (!strcmp(key, "Color")) {
							unsigned char r, g, b;

							char* color_context = NULL;
							r = atoi(strtok_s(value, comma, &color_context));
							g = atoi(strtok_s(NULL, comma, &color_context));
							b = atoi(strtok_s(NULL, none, &color_context));

							window.color.r = r;
							window.color.g = g;
							window.color.b = b;

						}

					}

				}
				if (!strcmp(line, "ButtonBegin")) {
					Button button;
					memset(&button, 0, sizeof(Button));

					while (fgets(line, sizeof(line), file)) {
						line[strcspn(line, "\n")] = 0;
						if (!strcmp(line, "ButtonEnd")) {
							buttons_list.buttons[buttons_list.count] = button;
							buttons_list.count++;
							break;
						}
						char* context = NULL;
						char* key = trim(strtok_s(line, eq, &context));
						char* value = trim(strtok_s(NULL, none, &context));

						if (!strcmp(key, "Position")) {

							memmove(value, value + 1, strlen(value + 1) + 1);
							value[strlen(value) - 1] = '\0';

							char* pos_context = NULL;
							int x, y;
							x = atoi(strtok_s(value, comma, &pos_context));
							y = atoi(strtok_s(NULL, none, &pos_context));

							button.position.x = x;
							button.position.y = y;


						}

						if (!strcmp(key, "Color")) {
							unsigned char r, g, b;

							char* color_context = NULL;
							r = atoi(strtok_s(value, comma, &color_context));
							g = atoi(strtok_s(NULL, comma, &color_context));
							b = atoi(strtok_s(NULL, none, &color_context));

							button.color.r = r;
							button.color.g = g;
							button.color.b = b;

						}

						if (!strcmp(key, "HighlightColor")) {

							unsigned char r, g, b;

							char* highlight_context = NULL;
							r = atoi(strtok_s(value, comma, &highlight_context));
							g = atoi(strtok_s(NULL, comma, &highlight_context));
							b = atoi(strtok_s(NULL, none, &highlight_context));

							button.highlight_color.r = r;
							button.highlight_color.g = g;
							button.highlight_color.b = b;

						}

						if (!strcmp(key, "Name")) {

							strcpy_s(button.name, sizeof(button.name), value);

						}

						if (!strcmp(key, "HiddenName")) {

							strcpy_s(button.hidden_name, sizeof(button.hidden_name), value);

						}

						if (!strcmp(key, "Size")) {
							char* size_context = NULL;
							char* w_str = strtok_s(value, comma, &size_context);
							char* h_str = strtok_s(NULL, none, &size_context);
							if (w_str && h_str) {
								button.size.width = atoi(w_str);
								button.size.height = atoi(h_str);
							}
						}

					}


				}

			}
		}
	}
	return menu;
}


void SystemRelease(Menu* menu) {
	memset(menu, 0, sizeof(Menu));
}
