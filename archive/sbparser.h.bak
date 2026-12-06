#ifndef SBPARSER_H
#define SBPARSER_H

#include <string>
#include <memory>
#include <unordered_map>

#include <instructions.h>

class SBParser {
    public:
        SBParser(const std::string& filePath);

        const StackBased::Instructions& getInstructions();
        const std::unordered_map<std::string, size_t>& getLabels();        
        void dumpInstructionsAndLabels();

    private:
        void loadAndValidateInstructions();

    private:
        StackBased::Instructions instructions_;
        std::unordered_map<std::string, size_t> labelsToAddress_;
        std::string filePath_;
};

#endif // SBPARSER_H