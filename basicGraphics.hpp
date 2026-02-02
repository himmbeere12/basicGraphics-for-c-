#ifndef BASIC_GRAPHICS_HPP
#define BASIC_GRAPHICS_HPP

#include <windows.h>
#include <string>
#include <vector>
#include <chrono>

/*
Copyright (c) 2026 [Dein Name/Unternehmen]

Hiermit wird unentgeltlich jeder Person, die eine Kopie dieser Software und der 
zugehörigen Dokumentationsdateien (die "Software") erhält, die Erlaubnis erteilt, 
sie uneingeschränkt zu nutzen, inklusive der Rechte zur Nutzung, Vervielfältigung, 
Änderung, Zusammenführung, Veröffentlichung und zum Verkauf.

DIE SOFTWARE WIRD OHNE JEDE GEWÄHRLEISTUNG BEREITGESTELLT. DIE AUTOREN ODER 
COPYRIGHTINHABER SIND IN KEINEM FALL HAFTBAR FÜR ANSPRÜCHE, SCHÄDEN ODER ANDERE 
HAFTUNGSGRÜNDE.
*/

namespace re {

    struct Color { int r, g, b; };
    struct RectData { int x, y, w, h; Color color; };
    struct Player { float x, y; int size; Color color; };

    static bool hit_false = false;
    static std::vector<RectData> alleVierecke;

    namespace internal {
        static HWND hwnd = NULL;
        static HDC hdcBuffer = NULL;
        static HBITMAP hbmBuffer = NULL;
        static COLORREF bgColor = RGB(0, 0, 0);
        static int frameCount = 0;
        static int currentFPS = 0;
        static auto lastTime = std::chrono::high_resolution_clock::now();
    }

    inline LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        if (uMsg == WM_DESTROY) { PostQuitMessage(0); exit(0); }
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }

    inline bool Init(const char* title, int width, int height) {
        WNDCLASS wc = { 0 };
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = GetModuleHandle(NULL);
        wc.lpszClassName = "RE_Engine";
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        RegisterClass(&wc);
        internal::hwnd = CreateWindowEx(0, wc.lpszClassName, title, WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, width, height, NULL, NULL, wc.hInstance, NULL);
        HDC hdc = GetDC(internal::hwnd);
        internal::hdcBuffer = CreateCompatibleDC(hdc);
        internal::hbmBuffer = CreateCompatibleBitmap(hdc, 2560, 1440);
        SelectObject(internal::hdcBuffer, internal::hbmBuffer);
        ReleaseDC(internal::hwnd, hdc);
        return true;
    }

    inline void WindowColor(Color c) {
        internal::bgColor = RGB(c.r, c.g, c.b);
    }

    inline void DrawRect(RectData data) {
        alleVierecke.push_back(data); 
        HBRUSH brush = CreateSolidBrush(RGB(data.color.r, data.color.g, data.color.b));
        RECT r = { data.x, data.y, data.x + data.w, data.y + data.h };
        FillRect(internal::hdcBuffer, &r, brush);
        DeleteObject(brush);
    }

    inline void DrawText(std::string text, int x, int y, Color c) {
        SetTextColor(internal::hdcBuffer, RGB(c.r, c.g, c.b));
        SetBkMode(internal::hdcBuffer, TRANSPARENT);
        TextOutA(internal::hdcBuffer, x, y, text.c_str(), (int)text.length());
    }

    inline void RenderWindow() {
        RECT cl;
        GetClientRect(internal::hwnd, &cl);
        HDC hdcReal = GetDC(internal::hwnd);
        BitBlt(hdcReal, 0, 0, cl.right, cl.bottom, internal::hdcBuffer, 0, 0, SRCCOPY);
        HBRUSH hbr = CreateSolidBrush(internal::bgColor);
        FillRect(internal::hdcBuffer, &cl, hbr);
        DeleteObject(hbr);
        alleVierecke.clear();
        ReleaseDC(internal::hwnd, hdcReal);
        
        internal::frameCount++;
        auto currentTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float> elapsed = currentTime - internal::lastTime;
        if (elapsed.count() >= 1.0f) {
            internal::currentFPS = internal::frameCount;
            internal::frameCount = 0;
            internal::lastTime = currentTime;
        }

        MSG msg;
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&msg); DispatchMessage(&msg); }
    }

    inline void ShowFPS(int x, int y, Color c) {
        std::string s = "FPS: " + std::to_string(internal::currentFPS);
        DrawText(s, x, y, c);
    }

    inline void initPlayer(Player& p, int size, Color c) {
        p.x = 100; p.y = 100; p.size = size; p.color = c;
    }

    inline void CheckCollision(Player& p, float& sx, float& sy) {
        hit_false = false;
        for (const auto& r : alleVierecke) {
            if (p.x < r.x + r.w && p.x + p.size > r.x && p.y < r.y + r.h && p.y + p.size > r.y) {
                hit_false = true;
                p.x -= sx;
                p.y -= sy;
                sx = 0;
                sy = 0;
                break;
            }
        }
    }
}

#endif