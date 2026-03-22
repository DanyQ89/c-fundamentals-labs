#include <windows.h>
#include <stdio.h>
#include "resource.h"
#include "header.h"


INT_PTR CALLBACK dialog_process(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) {
	switch (msg) {
		case WM_INITDIALOG:
			SetDlgItemTextA(hDlg, IDC_STATIC, (char*)lParam); // место где писать текст ошибки
			return TRUE;

		case WM_CLOSE: // нажатие на крестик
			EndDialog(hDlg, IDABORT);
			return TRUE;

		case WM_COMMAND: // при задействовании команды (назначаем кастомной команде вин имя)
			switch (LOWORD(wParam)) {

				case ID_IGNORE_ONE:
					EndDialog(hDlg, IDRETRY);
					return TRUE;

				case ID_IGNORE_ALL:
					EndDialog(hDlg, IDIGNORE);
					return TRUE;

				case ID_ABORT:
					EndDialog(hDlg, IDABORT);
					return TRUE;

			}

			break;

		}
	return FALSE;
}

int show_dialog(const char* msg, const char* file, int line) {
	char buffer[512];
	sprintf_s(buffer, sizeof(buffer), "Assertion failed: %s\nFile: %s\nLine: %d", msg, file, line);


	return DialogBoxParamA(GetModuleHandle(NULL),
		MAKEINTRESOURCE(DIALOG_WIN),
		NULL,
		dialog_process,
		(LPARAM)buffer);

}