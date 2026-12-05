#define NEW_VERSION

#ifdef NEW_VERSION
// beautified version.
#include <registerbasedinterpreter.h>
#include <stackbasedinterpreter.h>

#else
// cruel version but more readable.
#include <rbparser.h>
#include <rbexecutor.h>
#include <sbparser.h>
#include <sbexecutor.h>

#endif

#include <iostream>
#include <string>
#include <memory>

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


#ifdef NEW_VERSION

    if (stackBased) {
        StackbasedInterpreter interpreter(filePath);
        const auto& instructions = interpreter.getInstructions();
        if (instructions.empty()) {
            std::cerr << "Failed to load and validate instructions." << std::endl;
            return 1;
        }
        interpreter.dumpInstructionsAndLabels();
        interpreter.run();
    } else {
        RegisterBasedInterpreter interpreter(filePath);
        const auto& instructions = interpreter.getInstructions();
        if (instructions.empty()) {
            std::cerr << "Failed to load and validate instructions." << std::endl;
            return 1;
        }
        interpreter.dumpInstructionsAndLabels();
        interpreter.run();
    }

#else
    if (stackBased) {
        SBParser stackBasedParser(filePath);
        const auto& instructions = stackBasedParser.getInstructions();
        const auto& labelsToAddress = stackBasedParser.getLabels();
        if (instructions.empty()) {
            std::cerr << "Failed to load and validate instructions." << std::endl;
            return 1;
        }
        stackBasedParser.dumpInstructionsAndLabels();

        SBExecutor stackBasedExecutor;
        stackBasedExecutor.run(instructions, labelsToAddress);
    } else {
        RBParser registerBasedParser(filePath);
        const auto& instructions = registerBasedParser.getInstructions();
        const auto& labelsToAddress = registerBasedParser.getLabels();
        if (instructions.empty()) {
            std::cerr << "Failed to load and validate instructions." << std::endl;
            return 1;
        }
        registerBasedParser.dumpInstructionsAndLabels();

        RBExecutor regBasedExecutor;
        regBasedExecutor.run(instructions, labelsToAddress);
    }
#endif

    return 0;
}