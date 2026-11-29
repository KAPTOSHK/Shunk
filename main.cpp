#include "Shunk.hpp"

int main() {
    if (!Shunk::init({800, 600, "My Window"})) return -1;

    while (Shunk::windowIsOpen()) {
        if (!Shunk::pollEvents()) break;
        Shunk::beginFrame();
        Shunk::endFrame();
    }

    Shunk::shutdown();
    return 0;
}