#include <iostream>
#include <parser.h>


int main() {

    Parser parser("examples/test1.asm");
    if (!parser.getInstructions()) {
        std::cerr << "Failed to load and validate instructions." << std::endl;
        return 1;
    }
    parser.dumpInstructions();

    return 0;
}