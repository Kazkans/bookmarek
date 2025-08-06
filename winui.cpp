// winui.cpp
#define WIN32_LEAN_AND_MEAN
#include <string>
#include <windows.h>
#include <stdio.h>
#include <stdexcept>
#include <memory>

#include "winui.h"

// Window dimensions
constexpr int WINDOW_WIDTH = 290;
constexpr int WINDOW_HEIGHT = 35;
constexpr int EDIT_LEFT = 5;
constexpr int EDIT_TOP = 5;
constexpr int EDIT_WIDTH = WINDOW_WIDTH-2*EDIT_LEFT;
constexpr int EDIT_HEIGHT = WINDOW_HEIGHT-2*EDIT_TOP;

// RAII
auto brush_deleter = [](HBRUSH h) { if (h) DeleteObject(h); };
using BrushPtr = std::unique_ptr<std::remove_pointer<HBRUSH>::type, decltype(brush_deleter)>;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void SendCtrlC() {
    keybd_event(VK_CONTROL, 0, 0, 0);
    keybd_event('C', 0, 0, 0);
    Sleep(50); // Give it a little time
    keybd_event('C', 0, KEYEVENTF_KEYUP, 0);
    keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
}

std::string ReadClipboardText() {
    if (!OpenClipboard(NULL)) {
        throw std::runtime_error("Failed to open clipboard");
    }

    HANDLE hData = GetClipboardData(CF_TEXT);
    if (!hData) {
        CloseClipboard();
        throw std::runtime_error("Failed to get clipboard data");
    }

    char* pszText = static_cast<char*>(GlobalLock(hData));
    if (!pszText) {
        GlobalUnlock(hData);
        CloseClipboard();
        throw std::runtime_error("Failed to lock clipboard data");
    }

    std::string result(pszText);
    
    GlobalUnlock(hData);
    CloseClipboard();
	
	return result;
}

struct Pair run_app(int r, int g, int b) {	
	SendCtrlC();
	std::string txt = ReadClipboardText();
	
    char CLASS_NAME[64];
	snprintf(CLASS_NAME, sizeof(CLASS_NAME), "MyWndClass%d_%d_%d", r, g, b);

	POINT pt;
	if (!GetCursorPos(&pt)) {
		throw std::runtime_error("Failed to get cursor position");
	}

    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    BrushPtr brush(CreateSolidBrush(RGB(r, g, b)), brush_deleter);
	wc.hbrBackground = static_cast<HBRUSH>(brush.get());

    if (!RegisterClassEx(&wc)) {
		throw std::runtime_error("Failed to register window class");
	}

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        "",
        WS_POPUP | WS_VISIBLE,
        pt.x, pt.y, WINDOW_WIDTH, WINDOW_HEIGHT,
        NULL, NULL, wc.hInstance, NULL);
		
	if (!hwnd) {
		throw std::runtime_error("Failed to create main window");
	}

    HWND editHWND = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        "EDIT", "",
        WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
        EDIT_LEFT, EDIT_TOP, EDIT_WIDTH, EDIT_HEIGHT,
        hwnd, NULL, wc.hInstance, NULL);

	if (!editHWND) {
		DestroyWindow(hwnd);
		throw std::runtime_error("Failed to create edit control");
	}

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
	
	SetForegroundWindow(hwnd); // Bring main window to front
	SetFocus(editHWND);        // Set focus to the edit control

    MSG msg;
    while (GetMessage(&msg, hwnd, 0, 0)) {
		if(msg.message == 258 && msg.wParam == 13) {
			char buffer[256];
			GetWindowText(editHWND, buffer, sizeof(buffer));

			std::string desc = buffer; 
			DestroyWindow(hwnd);
			
			struct Pair p;
			p.url = txt;
			p.desc = desc;
			
			return p;
		}
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

	throw std::runtime_error("Window message loop failed");
}
