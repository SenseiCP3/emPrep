#include <iostream>
#include <parser.h>
#include <executor.h>
#include <string>

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: " << argv[0] << " [assembly-file]" << std::endl;
        return 2;
    }

    const std::string filePath = argc == 2 ? argv[1] : "examples/test1.asm";
    Parser parser(filePath);
    if (!parser.getInstructions()) {
        std::cerr << "Failed to load and validate instructions." << std::endl;
        return 1;
    }
    parser.dumpInstructions();

    Executor executor(parser.getInstructions(), parser.getLabels());
    executor.run();

    return 0;
}