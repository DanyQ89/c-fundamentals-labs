#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <assert.h>
#include <windows.h>
#include <locale.h>
#include <SDL.h>
#include <stdlib.h>
#include "meow/parsing.h"
#include "meow/types.h"
#include "meow/constants.h"

char* trim(char* str) {
	while (*str && (*str == ' ' || *str == '\t')) {
		str++;
	}

	return str;
}


Menu SystemInitialize(char* filename) {
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		Menu empty = { 0 };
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

					}


				}

			}
		}
	}

}

BlockList LevelInitialize(char* filename) {
	printf("Loading level: %s\n", filename);
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		printf("ERROR: Cannot open level file %s\n", filename);
		BlockList empty = { 0 };
		return empty;
	}
	printf("Level file opened, counting blocks...\n");

	char line[256];
	char* eq = "=";
	char* comma = ",";
	char* none = "";


	BlockList block_list = { 0 };

	while (fgets(line, sizeof(line), file)) {
		// РїРѕРёСЃРє РїРµСЂРІРѕРіРѕ РІС…РѕР¶РґРµРЅРёСЏ РІ СЃС‚СЂРѕРєСѓ Рё Р·Р°РјРµРЅР° РЅСѓР»РµРј
		line[strcspn(line, "\n")] = 0;

		// РїСЂРё СЃРѕРІРїР°РґРµРЅРёРё СЃС‚СЂРѕРє РІС‹РґР°РµС‚ 0
		if (!strcmp(line, "LevelStart")) {

			while (fgets(line, sizeof(line), file)) {
				line[strcspn(line, "\n")] = 0;

				if (!strcmp(line, "LevelEnd")) {



					fclose(file);

					return block_list;
				}

				if (!strcmp(line, "BlockBegin")) {
					Block block;

					// РѕС‡РёС‰Р°РµС‚ РїР°РјСЏС‚СЊ РІ РѕРєРЅРµ 
					memset(&block, 0, sizeof(Block));

					while (fgets(line, sizeof(line), file)) {
						line[strcspn(line, "\n")] = 0;


						if (!strcmp(line, "BlockEnd")) {

							block_list.block_list[block_list.count] = block;
							block_list.count++;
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

							block.position.x = x;
							block.position.y = y;


						}

						if (!strcmp(key, "Color")) {
							unsigned char r, g, b;

							char* color_context = NULL;
							r = atoi(strtok_s(value, comma, &color_context));
							g = atoi(strtok_s(NULL, comma, &color_context));
							b = atoi(strtok_s(NULL, none, &color_context));

							block.color.r = r;
							block.color.g = g;
							block.color.b = b;

						}

						if (!strcmp(key, "Size")) {
							// РєСѓРґР° РєРѕРїРёСЂРѕРІР°С‚СЊ, СѓРєР°Р·Р°С‚РµР»СЊ РЅР° РЅРѕРІСѓСЋ СЃС‚СЂРѕРєСѓ С‚.Рµ. СЃС‚СЂРѕРєСѓ СЃРѕ СЃРґРІРёРіРѕРј, РґР»РёРЅР° РЅРѕРІРѕР№ СЃС‚СЂРѕРєРё + РЅСѓР»РµРІРѕР№ СЌР»РµРјРµРЅС‚
							memmove(value, value + 1, strlen(value + 1) + 1);

							// СЃРґРІРёРіР°РµРј РЅР° СЌР»РµРјРµРЅС‚ РІР»РµРІРѕ Рё СЃС‚Р°РІРёРј С‚СѓРґР° РЅРѕР»СЊ, С‡С‚РѕР±С‹ СЃС‚СЂРѕРєРё РІРёРґРµР»Рё РєРѕРЅРµС† С‚Р°Рј
							value[strlen(value) - 1] = '\0';

							char* pos_context = NULL;
							int w, h;
							w = atoi(strtok_s(value, comma, &pos_context));
							h = atoi(strtok_s(NULL, none, &pos_context));

							block.size.width = w;
							block.size.height = h;
						}

						if (!strcmp(key, "Health")) {
							block.health = atoi(value);
						}

					}

				}



			}
		}
	}
	return block_list;
}


void SystemRelease(Menu* menu) {
	memset(menu, 0, sizeof(Menu));
}
