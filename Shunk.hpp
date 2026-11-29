#ifndef SHUNK_HPP
#define SHUNK_HPP

namespace Shunk {

    struct WindowDesc {
        int width;
        int height;
        const char* title;
    };

    using DrawCallback = void(*)();

	bool pollEvents();
    // --- жизненный цикл ---
    bool init(const WindowDesc& desc);   // создаёт окно, GL-контекст, настраивает GL
    void shutdown();                     // освобождает ВСЁ, что создал init
    bool windowIsOpen();

    // --- кадр ---
    void beginFrame();
    void endFrame();
    void setDrawCallback(DrawCallback cb);

    // --- примитивы ---
    void drawTrianglef(float xpos, float ypos, float zpos, float sizex, float sizey);
}

#endif