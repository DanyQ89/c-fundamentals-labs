#include <windows.h>
#include <stdio.h>
#include "resource.h"
#include "header.h"

Meow arr = { 0 };
int now_ind = 0;
int as_now_ind = 0;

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
					arr.meow[as_now_ind].ignore = 1;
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

int show_dialog(const char* msg,char* cond, const char* file, int line) {
	char buffer[512];
	sprintf_s(buffer, sizeof(buffer), "Assertion failed: %s\nFile: %s\nLine: %d", msg, file, line);

	int have = 0;
	for (int i = 0; i < arr.cnt; i++) {
		Line need_el = arr.meow[i];
		if (
			!strcpy_s(need_el.cond, sizeof(need_el.cond), cond) &&
			!strcpy_s(need_el.line, sizeof(need_el.line), line) &&
			!strcpy_s(need_el.file, sizeof(need_el.file), file)
			) {
			if (need_el.ignore == 1) {
				return;
			}
			have = 1;
			as_now_ind = i;
			break;

		}

	}
	if (!have) {
		now_ind++;
		arr.meow[now_ind].cond = cond;
		arr.meow[now_ind].line = line;
		arr.meow[now_ind].file = file;
		as_now_ind = now_ind;
	}

	

	return DialogBoxParamA(GetModuleHandle(NULL),
		MAKEINTRESOURCE(DIALOG_WIN),
		NULL,
		dialog_process,
		(LPARAM)buffer);

}