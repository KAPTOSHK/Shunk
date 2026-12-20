#ifndef SHUNK_HPP
#define SHUNK_HPP

#include <vector>
#include <string>

namespace Shunk {

    struct WindowDesc {
        int width;
        int height;
        const char* title;
    };

    struct Triangle {
        std::string name;
        float x, y, z, sizeX, sizeY;
    };

    struct Quad {
        std::string name;
        float x, y, z, sizeX, sizeY;
    };

	bool pollEvents();

    bool init(const WindowDesc& desc);
    void shutdown();
    bool windowIsOpen();

    void beginFrame();
    void endFrame();

    void draw(const Triangle& name);
    void draw(const Quad& name);
}

#endif