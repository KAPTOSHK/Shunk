#include "Shunk.hpp"
#include <windows.h>
#include <GL/gl.h>

namespace Shunk {

    struct WindowState {
        HWND hwnd = nullptr;
        HDC hdc = nullptr;
        HGLRC hrc = nullptr;
        HINSTANCE hinstance = nullptr;
        int width = 800;
        int height = 600;
        int bits = 32;
        bool fullscreen = false;
        bool closed = false;
        bool initialized = false;   // <-- защита от двойного init/shutdown
    };

    WindowState g_win;
    DrawCallback g_drawCallback = nullptr;

    // ---------- внутренние помощники ----------
    static void initGL() {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClearDepth(1.0);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glShadeModel(GL_SMOOTH);
        glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }

    static void onResize(int w, int h) {
        if (h == 0) h = 1;
        glViewport(0, 0, w, h);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        const double aspect = static_cast<double>(w) / h;
        if (aspect >= 1.0) glOrtho(-aspect, aspect, -1.0, 1.0, -1.0, 1.0);
        else               glOrtho(-1.0, 1.0, -1.0 / aspect, 1.0 / aspect, -1.0, 1.0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }

    static void destroyGLContext() {
        wglMakeCurrent(nullptr, nullptr);

        if (g_win.hrc) {
            wglDeleteContext(g_win.hrc);
            g_win.hrc = nullptr;
        }
        if (g_win.hdc && g_win.hwnd) {
            ReleaseDC(g_win.hwnd, g_win.hdc);
            g_win.hdc = nullptr;
        }
    }

    LRESULT CALLBACK WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        switch (uMsg) {
            case WM_CLOSE:
                DestroyWindow(hwnd);
                return 0;
            case WM_DESTROY:
                g_win.closed = true;
                PostQuitMessage(0);
                return 0;
            case WM_SIZE: {
                const int w = LOWORD(lParam);
                const int h = HIWORD(lParam);
                if (h > 0 && g_win.hrc != nullptr) {
                    g_win.width = w;
                    g_win.height = h;
                    onResize(w, h);
                }
                return 0;
            }
        }
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }

    // ---------- публичный API ----------

    bool init(const WindowDesc& desc) {
        if (g_win.initialized) return true;   // идемпотентность

        g_win.width  = (desc.width  > 0) ? desc.width  : 800;
        g_win.height = (desc.height > 0) ? desc.height : 600;
        g_win.bits = 32;
        g_win.fullscreen = false;
        g_win.closed = false;
        g_win.hinstance = GetModuleHandleA(nullptr);

        WNDCLASSA wc{};
        wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
        wc.lpfnWndProc = WndProc;
        wc.hInstance = g_win.hinstance;
        wc.hIcon = LoadIconA(nullptr, IDI_WINLOGO);
        wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);
        wc.lpszClassName = "ShunkOpenGLWindow";

        if (!RegisterClassA(&wc)) {
            return false;
        }

        DWORD dwExStyle = WS_EX_APPWINDOW | WS_EX_WINDOWEDGE;
        DWORD dwStyle = WS_OVERLAPPEDWINDOW;

        RECT rc{0, 0, g_win.width, g_win.height};
        AdjustWindowRectEx(&rc, dwStyle, FALSE, dwExStyle);

        g_win.hwnd = CreateWindowExA(
            dwExStyle, wc.lpszClassName,
            desc.title ? desc.title : "Shunk Window",
            dwStyle, CW_USEDEFAULT, CW_USEDEFAULT,
            rc.right - rc.left, rc.bottom - rc.top,
            nullptr, nullptr, g_win.hinstance, nullptr);

        if (!g_win.hwnd) { shutdown(); return false; }

        PIXELFORMATDESCRIPTOR pfd{};
        pfd.nSize = sizeof(pfd);
        pfd.nVersion = 1;
        pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
        pfd.iPixelType = PFD_TYPE_RGBA;
        pfd.cColorBits = static_cast<BYTE>(g_win.bits);
        pfd.cDepthBits = 24;
        pfd.iLayerType = PFD_MAIN_PLANE;

        g_win.hdc = GetDC(g_win.hwnd);
        if (!g_win.hdc) { shutdown(); return false; }

        const int pf = ChoosePixelFormat(g_win.hdc, &pfd);
        if (pf == 0 || !SetPixelFormat(g_win.hdc, pf, &pfd)) { shutdown(); return false; }

        g_win.hrc = wglCreateContext(g_win.hdc);
        if (!g_win.hrc || !wglMakeCurrent(g_win.hdc, g_win.hrc)) { shutdown(); return false; }

        ShowWindow(g_win.hwnd, SW_SHOW);
        SetForegroundWindow(g_win.hwnd);
        SetFocus(g_win.hwnd);

        initGL();
        onResize(g_win.width, g_win.height);

        g_win.initialized = true;
        return true;
    }

	bool pollEvents() {
    MSG msg;
    // Забираем все сообщения из очереди, пока они там есть
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
        // Если пришло сообщение о выходе (например, PostQuitMessage) — 
        // ставим флаг закрытия
        if (msg.message == WM_QUIT) {
            g_win.closed = true;
        }
        
        // Переводим виртуальные клавиши в символы (для текстового ввода)
        TranslateMessage(&msg);
        
        // Отправляем сообщение в WndProc (где обрабатываются WM_CLOSE, WM_SIZE и т.д.)
        DispatchMessage(&msg);
    }
    
    // Возвращаем true, если окно всё ещё открыто, и false, если его закрыли
    return !g_win.closed;
	}

    void shutdown() {
        // 1) GL-контекст (пока окно и DC живы)
        destroyGLContext();

        // 2) окно
        if (g_win.hwnd) {
            DestroyWindow(g_win.hwnd);
            g_win.hwnd = nullptr;
        }

        // 3) класс окна
        if (g_win.hinstance) {
            UnregisterClassA("ShunkOpenGLWindow", g_win.hinstance);
            g_win.hinstance = nullptr;
        }

        // 4) сброс состояния
        g_drawCallback = nullptr;
        g_win.closed = false;
        g_win.initialized = false;
    }

    bool windowIsOpen() { return g_win.initialized && !g_win.closed; }

    void setDrawCallback(DrawCallback cb) { g_drawCallback = cb; }

    void beginFrame() {
    	// 1. Очищаем буферы (цвет и глубину)
    	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    	
    	// 2. Сбрасываем матрицу вида (модельную), чтобы трансформации 
    	//    из прошлого кадра (например, glRotatef) не накапливались.
    	glMatrixMode(GL_MODELVIEW);
    	glLoadIdentity();
    	
    	// 3. (Опционально) Если вы используете камеру — здесь задаются 
    	//    gluLookAt() или glTranslatef() для сдвига мира.
	}
	
	void endFrame() {
    	// Показываем то, что нарисовали в заднем буфере (двойная буферизация)
    	SwapBuffers(g_win.hdc);
	}

    void drawTrianglef(float xpos, float ypos, float zpos, float sizex, float sizey) {
        glBegin(GL_TRIANGLES);
            glVertex3f(xpos,         ypos + sizey, zpos);
            glVertex3f(xpos + sizex, ypos,         zpos);
            glVertex3f(xpos - sizex, ypos,         zpos);
        glEnd();
    }
}