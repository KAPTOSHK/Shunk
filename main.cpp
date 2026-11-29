#include "Shunk.hpp"

int main() {
    if (!Shunk::init({800, 600, "My Window"})) return -1;

    while (Shunk::windowIsOpen()) {
        if (!Shunk::pollEvents()) break;
        Shunk::beginFrame();                                  // clear + reset
        Shunk::drawTrianglef(0.0f, 0.0f, 0.0f, 0.5f, 0.5f);   // рисуем
        Shunk::endFrame();
    }

    Shunk::shutdown();   // выгрузка всего, что создал init
    return 0;
}