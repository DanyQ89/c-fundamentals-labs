#include <string.h>
#include <stdbool.h>
#include <windows.h>
#include "types.h"
#include <SDL.h>
#include "constants.h"
#include "functions.h"



#include <shlobj.h>

#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "ole32.lib")

char* open_file_dialog(void) {
	HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
	if (SUCCEEDED(hr)) {
		IFileOpenDialog* pFileOpen = NULL;
		hr = CoCreateInstance(&CLSID_FileOpenDialog, NULL, CLSCTX_ALL, &IID_IFileOpenDialog, (void**)&pFileOpen);

		if (SUCCEEDED(hr)) {
			COMDLG_FILTERSPEC filters[] = {
				{ L"BMP Files", L"*.bmp" },
				{ L"All Files", L"*.*" }
			};
			pFileOpen->lpVtbl->SetFileTypes(pFileOpen, 2, filters); // СѓСЃС‚Р°РЅР°РІР»РёРІР°РµРј С„РёР»СЊС‚СЂС‹ С‚РёРїРѕРІ С„Р°Р№Р»РѕРІ
			pFileOpen->lpVtbl->SetFileTypeIndex(pFileOpen, 1); 

			hr = pFileOpen->lpVtbl->Show(pFileOpen, NULL);
			if (SUCCEEDED(hr)) {
				IShellItem* pItem = NULL;
				hr = pFileOpen->lpVtbl->GetResult(pFileOpen, &pItem);
				if (SUCCEEDED(hr)) {
					PWSTR pszFilePath = NULL;
					hr = pItem->lpVtbl->GetDisplayName(pItem, SIGDN_FILESYSPATH, &pszFilePath); // РїРѕР»СѓС‡Р°РµРј РїРѕР»РЅС‹Р№ РїСѓС‚СЊ С„Р°Р№Р»Р°
					if (SUCCEEDED(hr)) {
						int len = WideCharToMultiByte(CP_ACP, 0, pszFilePath, -1, NULL, 0, NULL, NULL);
						char* result = (char*)malloc(len);
						WideCharToMultiByte(CP_ACP, 0, pszFilePath, -1, result, len, NULL, NULL);
						CoTaskMemFree(pszFilePath);
						pItem->lpVtbl->Release(pItem);
						pFileOpen->lpVtbl->Release(pFileOpen);
						CoUninitialize();
						return result;
					}
					pItem->lpVtbl->Release(pItem);
				}
			}
			pFileOpen->lpVtbl->Release(pFileOpen);
		}
		CoUninitialize();
	}
	return NULL;
}

char* save_file_dialog(void) {
	HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
	if (SUCCEEDED(hr)) {
		IFileSaveDialog* pFileSave = NULL;
		hr = CoCreateInstance(&CLSID_FileSaveDialog, NULL, CLSCTX_ALL, &IID_IFileSaveDialog, (void**)&pFileSave);

		if (SUCCEEDED(hr)) {
			COMDLG_FILTERSPEC filters[] = {
				{ L"BMP Files", L"*.bmp" },
				{ L"All Files", L"*.*" }
			};
			pFileSave->lpVtbl->SetFileTypes(pFileSave, 2, filters);
			pFileSave->lpVtbl->SetFileTypeIndex(pFileSave, 1);
			pFileSave->lpVtbl->SetDefaultExtension(pFileSave, L"bmp");

			hr = pFileSave->lpVtbl->Show(pFileSave, NULL);
			if (SUCCEEDED(hr)) {
				IShellItem* pItem = NULL;
				hr = pFileSave->lpVtbl->GetResult(pFileSave, &pItem);
				if (SUCCEEDED(hr)) {
					PWSTR pszFilePath = NULL;
					hr = pItem->lpVtbl->GetDisplayName(pItem, SIGDN_FILESYSPATH, &pszFilePath);
					if (SUCCEEDED(hr)) {
						int len = WideCharToMultiByte(CP_ACP, 0, pszFilePath, -1, NULL, 0, NULL, NULL);
						char* result = (char*)malloc(len);
						WideCharToMultiByte(CP_ACP, 0, pszFilePath, -1, result, len, NULL, NULL);
						CoTaskMemFree(pszFilePath);
						pItem->lpVtbl->Release(pItem);
						pFileSave->lpVtbl->Release(pFileSave);
						CoUninitialize();
						return result;
					}
					pItem->lpVtbl->Release(pItem);
				}
			}
			pFileSave->lpVtbl->Release(pFileSave);
		}
		CoUninitialize();
	}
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
		char* hname = &menu->buttons_list.buttons[i].hidden_name;
		if (!colors && is_exclusive_button(hname)) {
			menu->buttons_list.buttons[i].focused = false;
			}
		else if (colors && is_color_button(hname)) {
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
			}
			else if (strcmp(name, "3px") == 0) {
				editor->size = 3;
				editor->tool = 0;
			}
			else if (strcmp(name, "5px") == 0) {
				editor->size = 5;
				editor->tool = 0;
			}
			else if (strcmp(name, "7px") == 0) {
				editor->size = 7;
				editor->tool = 0;
			}
			else if (strcmp(name, "E1px") == 0) {
				editor->size = 1;
				editor->tool = 1;
			}
			else if (strcmp(name, "E3px") == 0) {
				editor->size = 3;
				editor->tool = 1;
			}
			else if (strcmp(name, "E5px") == 0) {
				editor->size = 5;
				editor->tool = 1;
			}
			else if (strcmp(name, "E7px") == 0) {
				editor->size = 7;
				editor->tool = 1;
			}
			else if (strcmp(name, "Pencil") == 0) editor->tool = 0;
			else if (strcmp(name, "Eraser") == 0) editor->tool = 1;
			else if (strcmp(name, "Line") == 0) editor->tool = 2;
			else if (strcmp(name, "Rect") == 0) editor->tool = 3;
			else if (strcmp(name, "Circle") == 0) editor->tool = 4;
			else if (strcmp(name, "Fill") == 0) editor->tool = 5;
			else if (strcmp(name, "Red") == 0) editor->color = (SDL_Color){ 255,0,0,255 };
			else if (strcmp(name, "Orange") == 0) editor->color = (SDL_Color){ 255,165,0,255 };
			else if (strcmp(name, "Yellow") == 0) editor->color = (SDL_Color){ 255,255,0,255 };
			else if (strcmp(name, "Green") == 0) editor->color = (SDL_Color){ 0,255,0,255 };
			else if (strcmp(name, "Cyan") == 0) editor->color = (SDL_Color){ 0,255,255,255 };
			else if (strcmp(name, "Blue") == 0) editor->color = (SDL_Color){ 0,0,255,255 };
			else if (strcmp(name, "Purple") == 0) editor->color = (SDL_Color){ 128,0,128,255 };
			else if (strcmp(name, "Black") == 0) editor->color = (SDL_Color){ 0,0,0,255 };
			else if (strcmp(name, "White") == 0) editor->color = (SDL_Color){ 255,255,255,255 };
			else if (strcmp(name, "New") == 0) {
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

			}
			else if (strcmp(name, "Save") == 0) {
				char* filename = save_file_dialog();
				if (filename) {
					canvas_save(*canvas, filename);
					free(filename);
				}
			}
			else if (strcmp(name, "Open") == 0) {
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

			return name;
		}
	}

	return "None";
}

