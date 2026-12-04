#include <rbparser.h>
#include <rbexecutor.h>

#include <sbparser.h>
#include <sbexecutor.h>

#include <iostream>
#include <string>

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
        SBParser stackBasedParser(filePath);
        if (!stackBasedParser.getInstructions()) {
            std::cerr << "Failed to load and validate instructions." << std::endl;
            return 1;
        }
        stackBasedParser.dumpInstructionsAndLabels();

        SBExecutor stackBasedExecutor(
            stackBasedParser.getInstructions(), stackBasedParser.getLabels());
        stackBasedExecutor.run();        
    } else {
        RBParser registerBasedParser(filePath);
        if (!registerBasedParser.getInstructions()) {
            std::cerr << "Failed to load and validate instructions." << std::endl;
            return 1;
        }
        registerBasedParser.dumpInstructionsAndLabels();

        RBExecutor regBasedExecutor(
            registerBasedParser.getInstructions(), registerBasedParser.getLabels());
        regBasedExecutor.run();
    }

    return 0;
}