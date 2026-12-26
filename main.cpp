#define WIN32_LEAN_AND_MEAN
#include <SFML/Graphics.hpp>
#include <windows.h>
#include <shellapi.h>
#include <string>
#include <ixwebsocket/IXNetSystem.h>
#include <ixwebsocket/IXWebSocket.h>

void addTrayIcon(HWND trayHwnd);
void removeTrayIcon(HWND trayHwnd);
LRESULT CALLBACK mainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK trayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
bool isWindowAbove(HWND hwnd1, HWND hwnd2);

WNDPROC defaultWndProc = nullptr;
bool running = true;

auto main() -> int {

    //MAIN WINDOW
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const int screenX = GetSystemMetrics(SM_XVIRTUALSCREEN);
    const int screenY = GetSystemMetrics(SM_YVIRTUALSCREEN);
    const unsigned screenW = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    const unsigned screenH = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    auto mainWindow = sf::RenderWindow(sf::VideoMode({screenW, screenH}), "Wallpaper", sf::Style::None, sf::State::Windowed);
    mainWindow.setFramerateLimit(240);
    HWND mainHwnd = mainWindow.getNativeHandle();
    defaultWndProc = reinterpret_cast<WNDPROC>(SetWindowLongPtr(mainHwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(mainWndProc)));
    SetWindowLongPtr(mainHwnd, GWL_STYLE, (GetWindowLongPtr(mainHwnd, GWL_STYLE) & ~WS_POPUP));
    SetWindowLongPtr(mainHwnd, GWL_EXSTYLE, GetWindowLongPtr(mainHwnd, GWL_EXSTYLE) | WS_EX_TOOLWINDOW);
    SetWindowPos(mainHwnd, HWND_BOTTOM, screenX, screenY, screenW, screenH, SWP_NOACTIVATE);

    //TRANSPARENT TRAY WINDOW
    {
        WNDCLASS wc = {};
        wc.lpfnWndProc = trayWndProc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.lpszClassName = TEXT("Tray");
        RegisterClass(&wc);
    }
    HWND trayHwnd = CreateWindowEx(0, TEXT("Tray"), nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, GetModuleHandle(nullptr), nullptr);
    addTrayIcon(trayHwnd);

    //UTILITY
    std::string colorString = std::string("FFFFFF");

    ix::initNetSystem();

    ix::WebSocket ws;
    ix::WebSocket ws2;
    ws.setUrl("ws://10.0.0.207:8080");
    ws.setOnMessageCallback([&](const ix::WebSocketMessagePtr& msg) {
        if (msg->type == ix::WebSocketMessageType::Message)
            colorString = msg->str;
    });
    ws.start();
    ws2.setUrl("ws://10.0.0.212:8080");
    ws2.setOnMessageCallback([&](const ix::WebSocketMessagePtr& msg) {
        if (msg->type == ix::WebSocketMessageType::Message)
            colorString = msg->str;
    });
    ws2.start();

    //MAIN LOOP
    while (running) {

        while (mainWindow.pollEvent()) {}

        HWND taskbarHwnd = FindWindow(TEXT("Shell_TrayWnd"), nullptr);
        if (isWindowAbove(mainHwnd, taskbarHwnd)) {
            SetWindowPos(mainHwnd, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
        }

        //CLEAR AND DISPLAY
        sf::Color color;
        color.r = static_cast<std::uint8_t>(std::stoi(colorString.substr(0, 2), nullptr, 16));
        color.g = static_cast<std::uint8_t>(std::stoi(colorString.substr(2, 2), nullptr, 16));
        color.b = static_cast<std::uint8_t>(std::stoi(colorString.substr(4, 2), nullptr, 16));
        mainWindow.clear(color);
        mainWindow.display();

    }
}

void addTrayIcon(HWND trayHwnd) {
    NOTIFYICONDATA nid = {};
    nid.cbSize = sizeof(NOTIFYICONDATA);
    nid.hWnd = trayHwnd;
    nid.uID = 1;
    nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    nid.uCallbackMessage = WM_APP + 1;
    nid.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    lstrcpy(nid.szTip, TEXT("Wallpaper"));
    Shell_NotifyIcon(NIM_ADD, &nid);
}

void removeTrayIcon(HWND trayHwnd) {
    NOTIFYICONDATA nid = {};
    nid.cbSize = sizeof(NOTIFYICONDATA);
    nid.hWnd = trayHwnd;
    nid.uID = 1;
    Shell_NotifyIcon(NIM_DELETE, &nid);
}

LRESULT CALLBACK mainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_MOUSEACTIVATE)
        return MA_NOACTIVATE;
    return CallWindowProc(defaultWndProc, hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK trayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_APP + 1:
            switch (lParam) {
                case WM_RBUTTONUP: {
                    POINT pt;
                    GetCursorPos(&pt);
                    HMENU hMenu = CreatePopupMenu();
                    AppendMenu(hMenu, MF_STRING, 1001, TEXT("Quit"));
                    TrackPopupMenu(hMenu, TPM_BOTTOMALIGN | TPM_LEFTALIGN, pt.x, pt.y, 0, hwnd, nullptr);
                    DestroyMenu(hMenu);
                }
            }
        break;
        case WM_COMMAND:
            if (LOWORD(wParam) == 1001) {
                removeTrayIcon(hwnd);
                running = false;
            }
        break;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

bool isWindowAbove(HWND hwnd1, HWND hwnd2) {
    HWND hwnd = GetTopWindow(nullptr);
    while (hwnd) {
        if (hwnd == hwnd1) return true;
        if (hwnd == hwnd2) return false;
        hwnd = GetNextWindow(hwnd, GW_HWNDNEXT);
    }
    return false;
}
