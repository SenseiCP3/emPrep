#include <registerbasedinterpreter.h>
#include <stackbasedinterpreter.h>

#include <iostream>
#include <string>

namespace {
template <typename Interpreter>
int runInterpreter(Interpreter& interpreter) {
    const auto& instructions = interpreter.getInstructions();
    if (instructions.empty()) {
        std::cerr << "Failed to load and validate instructions." << std::endl;
        return 1;
    }

    interpreter.dumpInstructionsAndLabels();
    interpreter.run();
    return 0;
}
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " [assembly-file]" << "[-s]" << std::endl;
        return 2;
    }

    // -s to enable stack-based execution
    bool stackBased = false;
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "-s") {
            stackBased = true;
        }
    }

    const std::string filePath = (argc == 2) ? argv[1] : argv[2];

    if (stackBased) {
        StackbasedInterpreter interpreter(filePath);
        return runInterpreter(interpreter);
    } else {
        RegisterBasedInterpreter interpreter(filePath);
        return runInterpreter(interpreter);
    }

    return 0;
}