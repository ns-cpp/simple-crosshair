#include <windows.h>
#include <vector>

// Global vars
int crosshairSize = 10;       // start size
int colorIndex = 0;           // start color
bool isDot = false;           // dot or cross
const int WINDOW_SIZE = 200;  // overlay window size

// color list
std::vector<COLORREF> colors = {
    RGB(255, 0, 0),   // red
    RGB(0, 255, 0),   // green
    RGB(0, 0, 255),   // blue
    RGB(255, 255, 0), // yellow
    RGB(0, 255, 255), 
    RGB(255, 0, 255), 
    RGB(255, 255, 255)// white
};


bool IsKeyPressed(int vKey) {
    return (GetAsyncKeyState(vKey) & 1);
}


LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        
        HBRUSH bgBrush = CreateSolidBrush(RGB(0, 0, 0));
        FillRect(hdc, &ps.rcPaint, bgBrush);
        DeleteObject(bgBrush);

        
        HPEN hPen = CreatePen(PS_SOLID, 1, colors[colorIndex]);
        HBRUSH hBrush = CreateSolidBrush(colors[colorIndex]);
        HPEN oldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, hBrush);

        int centerX = WINDOW_SIZE / 2;
        int centerY = WINDOW_SIZE / 2;

        if (isDot) {
            
            int r = crosshairSize / 2 + 2; 
            Ellipse(hdc, centerX - r, centerY - r, centerX + r, centerY + r);
        }
        else {
            
            MoveToEx(hdc, centerX - crosshairSize, centerY, NULL);
            LineTo(hdc, centerX + crosshairSize, centerY );
            
            MoveToEx(hdc, centerX, centerY - crosshairSize, NULL);
            LineTo(hdc, centerX, centerY + crosshairSize);
        }

        
        SelectObject(hdc, oldPen);
        SelectObject(hdc, oldBrush);
        DeleteObject(hPen);
        DeleteObject(hBrush);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// Ana Fonksiyon
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"CrosshairOverlayClass";

    WNDCLASS wc = { };
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH); 

    RegisterClass(&wc);

    
    int screenX = GetSystemMetrics(SM_CXSCREEN);
    int screenY = GetSystemMetrics(SM_CYSCREEN);
    int posX = (screenX - WINDOW_SIZE) / 2;
    int posY = (screenY - WINDOW_SIZE) / 2;

    
    HWND hwnd = CreateWindowEx(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW,
        CLASS_NAME,
        L"Crosshair",
        WS_POPUP, 
        posX, posY, WINDOW_SIZE, WINDOW_SIZE,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) return 0;

    
    SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 0, LWA_COLORKEY);

    ShowWindow(hwnd, nCmdShow);

    
    MSG msg = { };
    while (true) {
        
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) break;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        
        bool needRedraw = false;

        
        if (IsKeyPressed(VK_NUMPAD9)) {
            crosshairSize++;
            if (crosshairSize > 100) crosshairSize = 100;
            needRedraw = true;
        }
        
        if (IsKeyPressed(VK_NUMPAD6)) {
            crosshairSize--;
            if (crosshairSize < 2) crosshairSize = 2;
            needRedraw = true;
        }
        
        if (IsKeyPressed(VK_NUMPAD7)) {
            colorIndex++;
            if (colorIndex >= colors.size()) colorIndex = 0;
            needRedraw = true;
        }
        
        if (IsKeyPressed(VK_NUMPAD8)) {
            isDot = !isDot;
            needRedraw = true;
        }

        
        if (IsKeyPressed(VK_END)) {
            PostQuitMessage(0);
        }

        
        if (needRedraw) {
            InvalidateRect(hwnd, NULL, TRUE);
        }

        
        Sleep(100);
    }

    return 0;
}
