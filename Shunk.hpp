#ifndef SHUNK_HPP
#define SHUNK_HPP

#include <vector>
#include <string>

std::vector<std::string> objectList;

namespace Shunk {

    struct WindowDesc {
        int width;
        int height;
        const char* title;
    };

    using DrawCallback = void(*)();

	bool pollEvents();

    bool init(const WindowDesc& desc);
    void shutdown();
    bool windowIsOpen();

    void beginFrame();
    void endFrame();

    void drawTriangle(std::string& objectList, float xpos, float ypos, float zpos, float sizex, float sizey);
}

#endif