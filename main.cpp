#include "Shunk.hpp"

int main() {
    if (!Shunk::init({800, 600, "My Window"})) return -1;

    Shunk::createTriangle("Player", 0.0f, 0.0f, 0.0f, 0.2f, 0.2f);
    Shunk::createTriangle("Enemy",  0.5f, 0.3f, 0.0f, 0.15f, 0.15f);

    while (Shunk::windowIsOpen()) {
        if (!Shunk::pollEvents()) break;
        Shunk::Object* player = Shunk::findObject("Player");
        if (player) {
            player->x += 0.001f; 
        }
        Shunk::beginFrame();
        Shunk::renderAll();
        Shunk::endFrame();
    }

    Shunk::shutdown();
    return 0;
}