#pragma once


#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <assert.h>
#include <windows.h>
#include <locale.h>

static int g_ignore_all = 0;
static int g_max_asserts = 0;
static int g_assert_cnt = 0;

INT_PTR CALLBACK dialog_process(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam);
int show_dialog(const char* msg, const char* file, int line);



#ifdef _DEBUG 
#define Assert(condition, message) \
    do { \
        if (!g_ignore_all && !(condition)) { \
            g_assert_cnt++; \
            if (g_max_asserts > 0 && g_assert_cnt > g_max_asserts) { \
                MessageBoxA(NULL, "Too many asserts", "Fatal", MB_OK | MB_ICONERROR); \
                exit(1); \
            } \
            int res = show_dialog(message, __FILE__, __LINE__); \
            if (res == IDABORT) exit(1); \
            else if (res == IDIGNORE) g_ignore_all = 1; \
        } \
    } while(0)
#else
    #define Assert(condition, message)
#endif


#define FatalError(condition, message, ret_value) \
	do { \
		if (!(condition)) { \
			MessageBoxA(NULL, message, "Fatal Error", MB_OK | MB_ICONERROR); \
			return ret_value; \
		} \
	} while(0) 


