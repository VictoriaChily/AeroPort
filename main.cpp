#include "Engine.h"
#include <iostream>

int main() {
    std::cout << std::fixed;
    std::cout.precision(2);
    Engine* engine = Engine::getInstance();
    engine->run();
    return 0;
}
