#include <stdio.h>
#include <locale.h>
#include <windows.h>
#include <io.h>
#define MAX_SIZE 100

void print_newline() {
	printf("\n");
}

void print_help() {
	printf("Р’РѕС‚ СЃС…РµРјР°:\nmain.exe [РєР°С‚Р°Р»РѕРі] [РјР°СЃРєР°(РјРѕР¶РЅРѕ СЃРєРѕР»СЊРєРѕ СѓРіРѕРґРЅРѕ)]\n");
}



int check_el(char set[][MAX_SIZE], char* name, int counter) {

	for (int i = 0; i < counter; i++) {
		if (strcmp(set[i], name) == 0) {
			return 1;
		}
	}
	return 0;
}

int main(int argc, char *argv[]) {
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);

	print_newline();

	if (argc == 2 && (strcmp(argv[1], "/?") == 0 || strcmp(argv[1], "-?") == 0)) {
		print_help();
		return 0;
	}

	if (argc < 3) {
		printf("РЎР»РёС€РєРѕРј РјР°Р»Рѕ РїР°СЂР°РјРµС‚СЂРѕРІ (РЅСѓР¶РЅРѕ РјРёРЅРёРјСѓРј 2 РЅРµ СЃС‡РёС‚Р°СЏ .exe) \n");
		print_help();
		return 1; // РЅСѓР¶РЅРѕ РґР»СЏ С‚РµСЃС‚РѕРІ
	}


	struct _finddata_t  file;
	char* catalog = argv[1]; 
	//char* need = "\0";
	char need[512];
	int cnt = 0;

	char meow_set[MAX_SIZE][MAX_SIZE];
	int has = 0;
	char* el = "\0";

	for (int i = 2; i < argc; i++) {
		sprintf(need, "%s/%s", catalog, argv[i]);


		// РЅРµ int, С‚Р°Рє РєР°Рє РїСЂРё СѓСЃРїРµС…Рµ РІС‹РґР°РµС‚ Р±РѕР»СЊС€РѕР№ СѓРєР°Р·Р°С‚РµР»СЊ
		intptr_t res = _findfirst(need, &file);

		if (res == -1) {
			continue;
		}
		do
		{
			el = file.name;
			has = check_el(meow_set, el, cnt);

			if (has == 0) {
				strcpy(meow_set[cnt], el);
				cnt++;
			}
		}
		while (_findnext(res, &file) == 0);


			
		_findclose(res);

	}

	if (cnt) {
		for (int i = 0; i < cnt; i++) {
			printf("%s\n", meow_set[i]);
		}
	}
	else {
		printf("РќРёС‡РµРіРѕ РЅРµ РЅР°Р№РґРµРЅРѕ");
	}

	return 0;
}


//F:\ProgramFilesX\Codes

