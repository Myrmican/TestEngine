#pragma comment(lib, "dwmapi.lib")

#include <windows.h>
#include <tchar.h>
#include <memory>
#include <dwmapi.h>
#include <iostream>
#include <client/ClientRunner.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

static TCHAR szWindowClass[] = _T("DesktopApp");
static TCHAR szTitle[] = _T("Test Client");
HINSTANCE hInst;

using namespace Client;

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif

WINDOWPLACEMENT g_wpPrev = { sizeof(g_wpPrev) };

static void ToggleFullscreen(HWND hwnd)
{
    DWORD dwStyle = GetWindowLong(hwnd, GWL_STYLE);
    if (dwStyle & WS_OVERLAPPEDWINDOW) {
        MONITORINFO mi = { sizeof(mi) };
        if (GetWindowPlacement(hwnd, &g_wpPrev) &&
            GetMonitorInfo(MonitorFromWindow(hwnd,
                MONITOR_DEFAULTTOPRIMARY), &mi)) {
            SetWindowLong(hwnd, GWL_STYLE,
                dwStyle & ~WS_OVERLAPPEDWINDOW);
            SetWindowPos(hwnd, HWND_TOP,
                mi.rcMonitor.left, mi.rcMonitor.top,
                mi.rcMonitor.right - mi.rcMonitor.left,
                mi.rcMonitor.bottom - mi.rcMonitor.top,
                SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        }
    } else {
        SetWindowLong(hwnd, GWL_STYLE,
            dwStyle | WS_OVERLAPPEDWINDOW);
        SetWindowPlacement(hwnd, &g_wpPrev);
        SetWindowPos(hwnd, NULL, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
            SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
    }
}

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow) {
    HBRUSH hBrush = CreateSolidBrush(RGB(30, 30, 30));

    WNDCLASSEX wcex{};
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0; // Set to 0 since we store data elsewhere
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, IDI_APPLICATION);
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = hBrush;
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(hInstance, IDI_APPLICATION);

    if (!RegisterClassEx(&wcex)) {
        MessageBox(NULL, _T("Call to RegisterClassEx failed!"), _T("Error"), MB_OK | MB_ICONERROR);
        DeleteObject(hBrush);
        return 1;
    }

    hInst = hInstance;

    if (GetConsoleWindow() != nullptr) {
        return 1;
    }

    if (!AllocConsole()) {
        return 1;
    }

    FILE* fpOut = nullptr;
    freopen_s(&fpOut, "CONOUT$", "w", stdout);

    std::ios::sync_with_stdio();
    std::cout.clear();

    //Create client window
    HWND hWnd = CreateWindowEx(
        0, szWindowClass, szTitle,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, WINDOW_WIDTH, WINDOW_HEIGHT,
        NULL, NULL, hInstance, NULL
    );

    BOOL value = TRUE;
    ::DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &value, sizeof(value));

    if (!hWnd) {
        DeleteObject(hBrush);
        return 1;
    }

    ShowWindow(hWnd, SW_MAXIMIZE);
    UpdateWindow(hWnd);

    ClientRunner* clientRunner = new ClientRunner();

    MSG msg{};
    bool isRunning = true;

    while (isRunning) {
        //Process all pending Windows OS events
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                isRunning = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        if (!isRunning) break;

		if (!IsIconic(hWnd)) {
			clientRunner->tick();
        }
        else {
            WaitMessage();
            clientRunner->resetClock();
        }
    }

    DeleteObject(hBrush);

    clientRunner->shutdown();
    delete clientRunner;

    return static_cast<int>(msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        EndPaint(hWnd, &ps);
        break;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    case WM_KEYDOWN:
        if (wParam == VK_F11) { //Toggle fullscreen using F11
            ToggleFullscreen(hWnd);
        }

        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}